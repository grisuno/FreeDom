/*
 * TDD suite for os_sandbox (Hito 4 - OS hardening).
 *
 * RED state until src/os_sandbox.c exists: this links and fails on purpose.
 *
 * The pure allowlist is tested directly. Enforcement is tested by forking:
 * os_harden is irreversible and process-wide, so the child applies it, probes
 * with raw syscalls, and reports via exit status; the parent makes the
 * assertions (the hardened child must not run cmocka).
 *
 * Build: make test   ;   ASan: make asan
 */

#define _GNU_SOURCE

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <string.h>
#include <cmocka.h>

#include <errno.h>
#include <fcntl.h>
#include <sched.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <linux/audit.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>

#include "os_sandbox.h"

/* --- pure policy --- */

static void test_policy_allows_safe(void **state) {
    (void)state;
    assert_true(os_policy_allows(__NR_read));
    assert_true(os_policy_allows(__NR_write));
    assert_true(os_policy_allows(__NR_getpid));
    assert_true(os_policy_allows(__NR_exit_group));
}

static void test_policy_denies_dangerous(void **state) {
    (void)state;
    assert_false(os_policy_allows(__NR_socket));
    assert_false(os_policy_allows(__NR_openat));
    assert_false(os_policy_allows(__NR_execve));
    assert_false(os_policy_allows(__NR_ptrace));
    assert_false(os_policy_allows(__NR_connect));
}

/* io_uring is a seccomp-bypass primitive (its IORING_OP_* operations are dispatched
 * without re-entering the syscall entry point the BPF filters), so none of its three
 * entry syscalls may ever be on the allowlist. Locks the deny-by-default invariant so
 * nobody can quietly add io_uring "for async I/O" (see spec/os_sandbox.md §13). */
static void test_policy_denies_io_uring(void **state) {
    (void)state;
    assert_false(os_policy_allows(__NR_io_uring_setup));
    assert_false(os_policy_allows(__NR_io_uring_enter));
    assert_false(os_policy_allows(__NR_io_uring_register));
}

static void test_policy_size(void **state) {
    (void)state;
    assert_true(os_policy_size() > 0);
}

/* --- enforcement (fork-based) --- */

/* KILL: a denied syscall must terminate the child with SIGSYS. */
static void test_harden_kills_denied_syscall(void **state) {
    (void)state;
    pid_t pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        if (os_harden(OS_VIOLATION_KILL) != OS_OK) _exit(98);
        (void)syscall(__NR_getpid); /* allowed: must survive */
        (void)syscall(__NR_socket, AF_INET, SOCK_STREAM, 0); /* denied -> SIGSYS */
        _exit(0); /* reached only if the filter failed to block */
    }
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFSIGNALED(st));
    assert_int_equal(WTERMSIG(st), SIGSYS);
}

/* Decoder filter: an open fails with EACCES and the process lives on (FFmpeg's lazy gconv
 * load), but everything else outside the allowlist still kills, and W^X still holds. */
static void test_harden_decoder_soft_open(void **state) {
    (void)state;
    assert_true(os_decoder_soft_denies(__NR_openat));
    assert_false(os_decoder_soft_denies(__NR_socket));
    assert_false(os_decoder_soft_denies(__NR_execve));
    pid_t pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        if (os_harden_decoder() != OS_OK) _exit(98);
        long r = syscall(__NR_openat, AT_FDCWD, "/etc/hostname", O_RDONLY, 0);
        _exit((r < 0 && errno == EACCES) ? 7 : 9);
    }
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFEXITED(st));
    assert_int_equal(WEXITSTATUS(st), 7);
    pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        if (os_harden_decoder() != OS_OK) _exit(98);
        void *x = mmap(NULL, 4096, PROT_READ | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        _exit(x == MAP_FAILED ? 11 : 10);   /* W^X kills before either */
    }
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFSIGNALED(st));
    assert_int_equal(WTERMSIG(st), SIGSYS);
    pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        if (os_harden_decoder() != OS_OK) _exit(98);
        (void)syscall(__NR_socket, AF_INET, SOCK_STREAM, 0);
        _exit(0);
    }
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFSIGNALED(st));
    assert_int_equal(WTERMSIG(st), SIGSYS);
}

/* KILL: an allowed syscall must pass and let the child exit cleanly. */
static void test_harden_allows_permitted_syscall(void **state) {
    (void)state;
    pid_t pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        if (os_harden(OS_VIOLATION_KILL) != OS_OK) _exit(98);
        long p = syscall(__NR_getpid);
        _exit(p > 0 ? 42 : 43);
    }
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFEXITED(st));
    assert_int_equal(WEXITSTATUS(st), 42);
}

/* ERRNO: a denied syscall must return -1/EPERM instead of killing. */
static void test_harden_errno_denies_with_eperm(void **state) {
    (void)state;
    pid_t pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        if (os_harden(OS_VIOLATION_ERRNO) != OS_OK) _exit(98);
        long r = syscall(__NR_socket, AF_INET, SOCK_STREAM, 0);
        _exit((r < 0 && errno == EPERM) ? 7 : 8);
    }
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFEXITED(st));
    assert_int_equal(WEXITSTATUS(st), 7);
}

/* KILL: io_uring_setup (the mandatory entry point of the whole subsystem -- no ring
 * exists without it) must be killed with SIGSYS. Proves a compromised worker cannot
 * stand up an io_uring instance to smuggle openat/connect past the BPF filter. */
static void test_harden_kills_io_uring_setup(void **state) {
    (void)state;
    pid_t pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        if (os_harden(OS_VIOLATION_KILL) != OS_OK) _exit(98);
        /* args are irrelevant: the filter rejects on the syscall number, before the
         * kernel inspects the params -> SIGSYS regardless of a valid setup struct. */
        (void)syscall(__NR_io_uring_setup, 1u, (void *)0);
        _exit(0); /* reached only if the filter failed to block it */
    }
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFSIGNALED(st));
    assert_int_equal(WTERMSIG(st), SIGSYS);
}

/* --- W^X: no executable memory (seccomp argument filtering) --- */

/* Pure mirror: mmap/mprotect are members of the allowlist but lose the request
 * when it asks for PROT_EXEC; other syscalls keep their membership decision. */
static void test_prot_allowed_wx(void **state) {
    (void)state;
    assert_true(os_prot_allowed(__NR_mmap, PROT_READ | PROT_WRITE));
    assert_false(os_prot_allowed(__NR_mmap, PROT_READ | PROT_EXEC));
    assert_false(os_prot_allowed(__NR_mprotect, PROT_EXEC));
    assert_true(os_prot_allowed(__NR_read, 0));             /* non-memory: allowed */
    assert_true(os_prot_allowed(__NR_munmap, 0));           /* memory, not prot-filtered */
    assert_false(os_prot_allowed(__NR_socket, PROT_READ));  /* denied stays denied */
}

/* KILL: a PROT_READ|PROT_WRITE mmap survives but a PROT_EXEC mmap is killed. */
static void test_harden_blocks_exec_mmap(void **state) {
    (void)state;
    pid_t pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        if (os_harden(OS_VIOLATION_KILL) != OS_OK) _exit(98);
        long rw = syscall(__NR_mmap, (void *)0, (size_t)4096,
                          PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, (off_t)0);
        if (rw == -1) _exit(60); /* a benign RW mapping must still work */
        (void)syscall(__NR_mmap, (void *)0, (size_t)4096,
                      PROT_READ | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, (off_t)0);
        _exit(0); /* reached only if the exec mapping was NOT blocked */
    }
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFSIGNALED(st));
    assert_int_equal(WTERMSIG(st), SIGSYS);
}

/* KILL: flipping a writable page to executable via mprotect is killed. */
static void test_harden_blocks_exec_mprotect(void **state) {
    (void)state;
    pid_t pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        if (os_harden(OS_VIOLATION_KILL) != OS_OK) _exit(98);
        long p = syscall(__NR_mmap, (void *)0, (size_t)4096,
                         PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, (off_t)0);
        if (p == -1) _exit(60);
        (void)syscall(__NR_mprotect, (void *)p, (size_t)4096, PROT_READ | PROT_EXEC);
        _exit(0); /* reached only if the exec flip was NOT blocked */
    }
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFSIGNALED(st));
    assert_int_equal(WTERMSIG(st), SIGSYS);
}

/* The W^X args[2] low-word load assumes a little-endian ABI. Both arches the seccomp
 * port enables (x86_64, aarch64) must carry the LE bit; a big-endian arch must never
 * be enabled silently (PROT_EXEC would land in the high word and the check be bypassed).
 * Runs on any host since the AUDIT_ARCH_* tokens are arch-independent constants. */
static void test_seccomp_arches_are_le(void **state) {
    (void)state;
    assert_true((AUDIT_ARCH_X86_64  & __AUDIT_ARCH_LE) != 0);
    assert_true((AUDIT_ARCH_AARCH64 & __AUDIT_ARCH_LE) != 0);
}

/* --- anti-dump (no core / no foreign ptrace) --- */

/* Probed BEFORE seccomp so prctl/getrlimit are still reachable: after os_no_dump
 * the process is undumpable and the core-file limit is zero. */
static void test_no_dump_undumpable(void **state) {
    (void)state;
    pid_t pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        if (os_no_dump() != OS_OK) _exit(98);
        if (prctl(PR_GET_DUMPABLE) != 0) _exit(70);
        struct rlimit rl;
        if (getrlimit(RLIMIT_CORE, &rl) != 0) _exit(71);
        _exit(rl.rlim_cur == 0 ? 42 : 72);
    }
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFEXITED(st));
    assert_int_equal(WEXITSTATUS(st), 42);
}

/* --- worker memory cap (spec/os_sandbox.md 14) --- */

#ifndef __has_feature
#define __has_feature(x) 0   /* GCC < 14 and static analysers */
#endif
#if defined(__SANITIZE_ADDRESS__) || __has_feature(address_sanitizer)
#define FREEDOM_TEST_ASAN 1
#endif

/* Past the cap malloc fails (the process lives); a lower existing limit is never raised. */
static void test_cap_memory_denies_past_cap(void **state) {
    (void)state;
#ifdef FREEDOM_TEST_ASAN
    skip();
#else
    assert_int_equal(os_cap_memory(0), OS_ERR_RLIMIT);
    pid_t pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        if (os_cap_memory((size_t)64 << 20) != OS_OK) _exit(98);
        char *volatile p = malloc((size_t)256 << 20);   /* volatile: GCC may elide an unused pair */
        if (p != NULL) { p[0] = 1; free(p); _exit(50); }
        if (os_cap_memory((size_t)1 << 30) != OS_OK) _exit(97);
        struct rlimit rl;
        if (getrlimit(RLIMIT_DATA, &rl) != 0) _exit(71);
        _exit(rl.rlim_cur == ((rlim_t)64 << 20) ? 42 : 72);
    }
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFEXITED(st));
    assert_int_equal(WEXITSTATUS(st), 42);
#endif
}

/* --- Landlock filesystem confinement --- */

static void test_landlock_abi_present(void **state) {
    (void)state;
    assert_true(os_landlock_abi() > 0); /* this host supports Landlock */
}

/* deny-all: after restricting with no rules, opening any file must fail EACCES. */
static void test_landlock_deny_all(void **state) {
    (void)state;
    pid_t pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        if (os_landlock_restrict(NULL, 0) != OS_OK) _exit(98);
        int fd = open("/etc/hostname", O_RDONLY);
        if (fd >= 0) { close(fd); _exit(50); } /* should not be reachable */
        _exit(errno == EACCES ? 51 : 52);
    }
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFEXITED(st));
    assert_int_equal(WEXITSTATUS(st), 51);
}

/* allow-read: a read rule on a temp dir lets reads inside through and blocks
 * everything else. */
static void test_landlock_allow_read(void **state) {
    (void)state;
    char dir[] = "/tmp/freedom_ll_XXXXXX";
    assert_non_null(mkdtemp(dir));
    char file[64];
    snprintf(file, sizeof file, "%s/f", dir);
    int wfd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    assert_true(wfd >= 0);
    assert_int_equal(write(wfd, "ok", 2), 2);
    close(wfd);

    pid_t pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        os_fs_rule rules[] = { { dir, OS_FS_READ } };
        if (os_landlock_restrict(rules, 1) != OS_OK) _exit(98);
        int in = open(file, O_RDONLY);          /* inside the rule: allowed */
        if (in < 0) _exit(60);
        close(in);
        int out = open("/etc/hostname", O_RDONLY); /* outside: denied */
        if (out >= 0) { close(out); _exit(61); }
        _exit(errno == EACCES ? 62 : 63);
    }
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);

    unlink(file);
    rmdir(dir);

    assert_true(WIFEXITED(st));
    assert_int_equal(WEXITSTATUS(st), 62);
}

/* --- namespace isolation --- */

/* The pure flag set: the worker requests an isolated network (no remote access),
 * a user namespace (the unprivileged enabler), and IPC + UTS isolation. */
static void test_namespace_flags(void **state) {
    (void)state;
    int f = os_namespace_flags();
    assert_true((f & CLONE_NEWNET) != 0);   /* no network: the worker never fetches */
    assert_true((f & CLONE_NEWUSER) != 0);  /* enables the rest unprivileged */
    assert_true((f & CLONE_NEWIPC) != 0);
    assert_true((f & CLONE_NEWUTS) != 0);
}

/* The net-namespace inode of a process. Returns 0 on failure. */
static unsigned long net_ns_inode(void) {
    struct stat sb;
    if (stat("/proc/self/ns/net", &sb) != 0) return 0UL;
    return (unsigned long)sb.st_ino;
}

/* Enforcement (fork-based, like os_harden): the child detaches and must land in a
 * DIFFERENT network namespace than the parent. Where unprivileged user namespaces
 * are disabled the child reports a skip; both outcomes are acceptable for the
 * suite (it is best-effort defense in depth), and on a host that allows them the
 * isolation must actually take effect. */
static void test_namespace_isolate_changes_netns(void **state) {
    (void)state;
    unsigned long parent_ns = net_ns_inode();
    pid_t pid = fork();
    assert_int_not_equal(pid, -1);
    if (pid == 0) {
        os_status rc = os_isolate_namespaces();
        if (rc == OS_ERR_UNSUPPORTED) _exit(80);       /* userns disabled: skip */
        if (rc != OS_OK) _exit(44);                    /* unexpected failure */
        unsigned long child_ns = net_ns_inode();
        if (child_ns == 0UL || parent_ns == 0UL) _exit(45);
        _exit(child_ns != parent_ns ? 42 : 43);        /* 42: isolated */
    }
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFEXITED(st));
    int code = WEXITSTATUS(st);
    assert_true(code == 42 || code == 80); /* isolated, or skipped on a locked host */
}

/* Helper denylist (GPU process): the pure mirror names the escapes and keeps the driver's
 * ordinary calls; enforced, exec kills, a network socket is refused, AF_UNIX and files work. */
static void test_helper_denylist(void **state) {
    (void)state;
    assert_true(os_helper_denies(SYS_execve));
    assert_true(os_helper_denies(SYS_ptrace));
    assert_true(os_helper_denies(SYS_connect));
    assert_true(os_helper_denies(SYS_io_uring_setup));
    assert_true(os_helper_denies(SYS_bpf));
    assert_false(os_helper_denies(SYS_ioctl));
    assert_false(os_helper_denies(SYS_mmap));
    assert_false(os_helper_denies(SYS_openat));
    assert_false(os_helper_denies(SYS_clone));
    pid_t pid = fork();
    assert_true(pid >= 0);
    if (pid == 0) {
        if (os_helper_harden() != OS_OK) _exit(2);
        int u = socket(AF_UNIX, SOCK_STREAM, 0);
        if (u < 0) _exit(3);
        close(u);
        errno = 0;
        if (socket(AF_INET, SOCK_STREAM, 0) >= 0 || errno != EACCES) _exit(4);
        int f = open("/dev/null", O_RDONLY);
        if (f < 0) _exit(5);
        close(f);
        char *argv[] = { (char *)"true", NULL };
        errno = 0;
        execve("/bin/true", argv, NULL);
        if (errno != EACCES) _exit(6);
        syscall(SYS_ptrace, 0L, 0L, 0L, 0L);   /* PTRACE_TRACEME: killed */
        _exit(7);
    }
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_true(WIFSIGNALED(st));
    assert_int_equal(WTERMSIG(st), SIGSYS);
}

/* A helper never spawns helpers: this is what stops a main() without its dispatch from forking for ever. */
static void test_helper_image(void **state) {
    (void)state;
#define IS(s) os_cmdline_is_helper(s, sizeof(s) - 1)
    assert_true(IS("freedom\0--tab-worker\0" "3\0" "4\0"));
    assert_true(IS("freedom\0--media-decoder\0" "3\0" "4\0"));
    assert_true(IS("freedom\0--gpu-process\0"));
    assert_true(IS("freedom\0--gpu-process"));
    assert_false(IS("freedom\0"));
    assert_false(IS("freedom"));
    assert_false(IS(""));
    assert_false(IS("freedom\0--tab-work"));
    assert_false(IS("freedom\0--tab-workers\0"));
    assert_false(IS("--tab-worker\0https://a.test/\0"));
    assert_false(IS("freedom\0https://a.test/\0--tab-worker\0"));
#undef IS
    assert_false(os_cmdline_is_helper(NULL, 0));
    assert_false(os_is_helper_image());
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_policy_allows_safe),
        cmocka_unit_test(test_policy_denies_dangerous),
        cmocka_unit_test(test_policy_denies_io_uring),
        cmocka_unit_test(test_policy_size),
        cmocka_unit_test(test_harden_kills_denied_syscall),
        cmocka_unit_test(test_harden_decoder_soft_open),
        cmocka_unit_test(test_harden_allows_permitted_syscall),
        cmocka_unit_test(test_harden_errno_denies_with_eperm),
        cmocka_unit_test(test_harden_kills_io_uring_setup),
        cmocka_unit_test(test_prot_allowed_wx),
        cmocka_unit_test(test_harden_blocks_exec_mmap),
        cmocka_unit_test(test_harden_blocks_exec_mprotect),
        cmocka_unit_test(test_seccomp_arches_are_le),
        cmocka_unit_test(test_no_dump_undumpable),
        cmocka_unit_test(test_landlock_abi_present),
        cmocka_unit_test(test_landlock_deny_all),
        cmocka_unit_test(test_landlock_allow_read),
        cmocka_unit_test(test_namespace_flags),
        cmocka_unit_test(test_namespace_isolate_changes_netns),
        cmocka_unit_test(test_helper_denylist),
        cmocka_unit_test(test_cap_memory_denies_past_cap),
        cmocka_unit_test(test_helper_image),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
