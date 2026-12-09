# Confinement of the media decoder process

[Back to README](../README.md)

Freedom decodes video and audio out of process: a helper converts MPEG-TS/HLS
segments (H.264/H.265 + AAC) into ARGB frames and PCM S16, and the GUI plays
them paced by presentation timestamps against the wall clock. FFmpeg is the
largest third-party C surface in the tree, so the helper is confined like any
other untrusted-content worker. The contract is
[spec/media_decoder.md](../spec/media_decoder.md).

## What changed

Until the confinement work that followed the WebGL change (tanda 122 in the
specs), the decoder was described as running under an
`OS_PROFILE_MEDIA_DECODER` profile that did not actually exist: it had no
confinement, and if the re-exec failed it would decode inside a `fork` copy of
the GUI process, inheriting the GUI's memory. That is now closed.

The helper is `--media-decoder <out_fd> <cmd_fd>`, a `fork` + `exec` of
`/proc/self/exe`. Before it reads its first command it calls
`decoder_confine()`:

1. **Silence FFmpeg's logger.** The default logger calls `isatty` and writes to
   the inherited stderr, so hostile media would choose what lands on the
   parent's terminal, and the `ioctl` is outside the seccomp filter. An
   `av_log_set_callback` that does nothing replaces it.
2. **No core dumps / no ptrace.** `os_no_dump()`.
3. **Namespaces.** `os_isolate_namespaces()`: user, network, IPC and UTS. If
   the kernel forbids unprivileged namespaces, seccomp remains the mandatory
   boundary.
4. **Landlock with no rules at all.** Every filesystem path is denied.
5. **`os_harden_decoder()`.** The worker's seccomp allowlist with W^X and kill
   on violation, with one exception: `open` and `openat` fail with `EACCES`
   instead of killing the process.

If any step fails, `media_decoder_run` returns before parsing a byte. If the
`exec` fails, the child calls `_exit(1)`: it never decodes in a copy of the
GUI's memory. The parent then sees the pipe close and treats the media as
undecodable.

## Why `openat` answers `EACCES`

FFmpeg's MPEG-TS demuxer calls `iconv_open` for the DVB service name in the SDT,
and glibc lazily opens a gconv module for it. Killing that `open` made every HLS
stream lose its video (measured with strace). Failing it softly grants nothing:
Landlock already denies every path, and W^X prevents loading code. So the
decoder can continue while the file stays unreadable.

## Tests

- `tests/test_media_frames.c`: `Seccomp: 2` and `NoNewPrivs: 1` read from
  `/proc/<pid>/status`; a real TS segment with an SDT decodes while confined.
  The test is red with each of the confinement steps reverted.
- `tests/test_os_sandbox.c`: `test_harden_decoder_soft_open` checks the filter's
  behavior (an `open` gets `EACCES`, a forbidden syscall still kills).

## Relationship to the GPU helper

Both helpers load a large third-party library, but their policies differ on
purpose. FFmpeg's needs are known and small, so the decoder gets an allowlist.
A proprietary GPU driver's syscall set is unknowable, so the GPU process gets a
denylist instead; see [WEBGL.md](WEBGL.md).
