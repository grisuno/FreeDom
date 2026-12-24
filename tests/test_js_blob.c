/*
 * test_js_blob -- Blob, File, FileReader, FormData and the files of <input type=file> (spec/js_blob.md),
 * through a real confined worker: the bytes of a picked file stay with the parent until they are read.
 */
#define _GNU_SOURCE
#include <fcntl.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <cmocka.h>

#include "tab.h"

static char sent[512];
static size_t sent_len;

static int fake_fetch(void *ctx, const char *method, const char *url, const char *body, size_t blen,
                      int *status, char **rbody, size_t *rlen, char **rctype) {
    (void)ctx; (void)method; (void)url;
    sent_len = blen < sizeof sent - 1 ? blen : sizeof sent - 1;
    memcpy(sent, body, sent_len);
    sent[sent_len] = '\0';
    *status = 200;
    *rbody = strdup("ok");
    *rlen = 2;
    *rctype = strdup("text/plain");
    return 0;
}

static void expect(tab *t, const char *js, const char *want) {
    tab_eval_result r;
    assert_int_equal(tab_eval(t, js, strlen(js), &r), TAB_OK);
    if (r.is_exception || r.value == NULL || strcmp(r.value, want) != 0)
        print_message("%s\n  = %s\n  want %s\n", js, r.value != NULL ? r.value : "(null)", want);
    assert_int_equal(r.is_exception, 0);
    assert_string_equal(r.value, want);
    tab_eval_result_free(&r);
}

static tab *page(const char *html, tab_page *p) {
    tab *t = NULL;
    memset(p, 0, sizeof *p);
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_set_fetcher(t, fake_fetch, NULL);
    assert_int_equal(tab_load_full(t, html, strlen(html), "https://up.example/", 1, 0, 0, p), TAB_OK);
    return t;
}

static void ticks(tab *t) {
    tab_page p;
    for (int i = 0; i < 4; ++i) {
        memset(&p, 0, sizeof p);
        (void)tab_tick(t, 20, &p);
        tab_page_free(&p);
    }
}

static void test_blob(void **state) {
    (void)state;
    tab_page p;
    tab *t = page("<p>x</p>", &p);
    expect(t, "var b=new Blob(['h\\u00e9llo',new Uint8Array([1,2]),new Blob(['zz'])],{type:'Text/PLAIN'}); [b.size,b.type,b.slice(-2).size,b.slice(1,3,'a/b').type].join()",
           "10,text/plain,2,a/b");
    expect(t, "var out=''; b.text().then(function(v){ out=v.length+v.slice(-2); }); b.slice(0,1).arrayBuffer().then(function(v){ out+='/'+v.byteLength; }); 1", "1");
    expect(t, "out", "9zz/1");
    expect(t, "var f=new File(['abc'],'a.txt',{type:'text/plain',lastModified:42}); [f.name,f.size,f.lastModified,f instanceof Blob,String(f)].join()",
           "a.txt,3,42,true,[object File]");
    expect(t, "try{ new File(['x']); 'no' }catch(e){ e instanceof TypeError }", "true");
    expect(t, "try{ new Blob('x'); 'no' }catch(e){ e instanceof TypeError }", "true");
    expect(t, "try{ new FileList(); 'no' }catch(e){ e instanceof TypeError }", "true");
    expect(t, "Object.keys(b).concat(Object.keys(f)).length", "0");
    tab_page_free(&p);
    tab_close(t);
}

static void test_reader(void **state) {
    (void)state;
    tab_page p;
    tab *t = page("<p>x</p>", &p);
    expect(t, "var log=[], r=new FileReader(); ['loadstart','progress','load','loadend'].forEach(function(k){ r.addEventListener(k,function(e){ log.push(k+e.loaded); }); });"
              "r.onload=function(e){ log.push('on:'+(e.target===r)+':'+r.result); }; r.readAsDataURL(new Blob(['abc'],{type:'a/b'}));"
              "var busy=''; try{ r.readAsText(new Blob([])); }catch(e){ busy=e.name; } [r.readyState,log.length,busy].join()", "1,0,InvalidStateError");
    ticks(t);
    expect(t, "log.join()", "loadstart0,progress3,load3,on:true:data:a/b;base64,YWJj,loadend3");
    expect(t, "[r.readyState,r instanceof EventTarget,FileReader.DONE].join()", "2,true,2");
    expect(t, "log=[]; r.onload=null; r.readAsText(new Blob(['x'])); r.addEventListener('abort',function(){ log.push('abort'); }); r.abort(); [r.result===null,r.error.name].join()", "true,AbortError");
    ticks(t);
    expect(t, "log.join()", "abort,loadend0");
    tab_page_free(&p);
    tab_close(t);
}

static void test_picked_file(void **state) {
    (void)state;
    char path[] = "/tmp/jbl_XXXXXX.txt", line[256];
    int fd = mkstemps(path, 4);
    assert_true(fd >= 0);
    assert_int_equal(write(fd, "file bytes", 10), 10);
    close(fd);
    tab_page p, q;
    tab *t = page("<form id=f enctype='multipart/form-data' method=post action='/up'><input type=file id=i name=doc accept='.txt' multiple>"
                  "<input name=t value=v></form><script>var log=[]; ['input','change','cancel'].forEach(function(k){"
                  " document.getElementById('i').addEventListener(k,function(e){ log.push(k+this.files.length+e.isTrusted); }); });</script>", &p);
    /* the control reaches the window with what it accepts, and never a value of the page's */
    int seen = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->kind != PV_INPUT || r->input_type != PV_IN_FILE) continue;
        seen = 1;
        assert_string_equal(r->text, ".txt");
        assert_int_equal(r->checked, 1);
        assert_int_equal(r->form_method, PV_METHOD_POST_MULTIPART);
    }
    assert_true(seen);
    tab_page_free(&p);
    expect(t, "var i=document.getElementById('i'); [i.files.length,i.value,String(i.files),document.querySelector('[name=t]').files].join()", "0,,[object FileList],");
    expect(t, "try{ i.value='/etc/passwd'; 'set' }catch(e){ e.name }", "InvalidStateError");

    size_t n = tab_grant_file(t, path, line, sizeof line);
    assert_true(n > 0);
    int node = -1;
    tab_eval_result er;
    assert_int_equal(tab_eval(t, "i._h", 4, &er), TAB_OK);
    node = atoi(er.value);
    tab_eval_result_free(&er);
    memset(&q, 0, sizeof q);
    assert_int_equal(tab_ws_event(t, node, TAB_WSE_FILES, 0, line, n, &q), TAB_OK);
    tab_page_free(&q);
    expect(t, "log.join()", "input1true,change1true");
    expect(t, "var g=i.files[0]; [g.name.slice(0,4),g.size,g.type,g.lastModified>0,i.value.indexOf('C:\\\\fakepath\\\\jbl_'),i.files.item(0)===g].join()", "jbl_,10,text/plain,true,0,true");
    expect(t, "JSON.stringify(g)+Object.getOwnPropertyNames(g).length", "{}0");
    expect(t, "var got=''; g.slice(5).text().then(function(v){ got=v; }); 1", "1");
    expect(t, "got", "bytes");

    /* the bytes go into a request the page builds */
    expect(t, "var x=new XMLHttpRequest(); x.open('POST','/up',false); x.send(new FormData(document.getElementById('f'))); x.status", "200");
    assert_non_null(strstr(sent, "name=\"doc\"; filename=\"jbl_"));
    assert_non_null(strstr(sent, "Content-Type: text/plain\r\n\r\nfile bytes\r\n"));

    /* and into a submission, as one operation of the page */
    static const char go[] = "document.getElementById('f').submit()";
    assert_int_equal(tab_eval(t, go, sizeof go - 1, &er), TAB_OK);
    tab_eval_result_free(&er);
    memset(&q, 0, sizeof q);
    assert_int_equal(tab_tick(t, 1, &q), TAB_OK);
    const tab_ws_op *op = NULL;
    for (size_t k = 0; k < q.nws; ++k) if (q.ws[k].kind == TAB_WS_FORM_MULTIPART) op = &q.ws[k];
    assert_non_null(op);
    assert_int_equal(strncmp(op->data, "/up\n--", 6), 0);
    assert_non_null(memmem(op->data, op->len, "\r\n\r\nfile bytes\r\n", 16));
    tab_page_free(&q);

    /* cancelled: the files stay, the page is told */
    memset(&q, 0, sizeof q);
    assert_int_equal(tab_ws_event(t, node, TAB_WSE_FILES, 0, "", 0, &q), TAB_OK);
    tab_page_free(&q);
    expect(t, "log[2]+i.files.length", "cancel1true1");

    /* a file that changed no longer reads; neither does it from the next document */
    fd = open(path, O_WRONLY | O_TRUNC);
    assert_true(fd >= 0);
    close(fd);
    expect(t, "got=''; g.text().catch(function(e){ got=e.name; }); 1", "1");
    expect(t, "got", "NotReadableError");
    unlink(path);
    tab_close(t);
}

static void test_pick_request(void **state) {
    (void)state;
    tab_page p;
    tab *t = page("<label for=i id=l>x</label><input type=file id=i accept='image/*'><script>document.getElementById('l').click();</script>", &p);
    int asks = 0;
    for (size_t k = 0; k < p.nws; ++k)
        if (p.ws[k].kind == TAB_WS_FILES) { ++asks; assert_string_equal(p.ws[k].data, "?0\nimage/*"); }
    assert_int_equal(asks, 1);
    tab_page_free(&p);
    tab_close(t);
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_blob),
        cmocka_unit_test(test_reader),
        cmocka_unit_test(test_picked_file),
        cmocka_unit_test(test_pick_request),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
