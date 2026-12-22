/* The geometry the shipped binary gives to small pages, each value measured in Firefox (`make geom`):
 * generated items, legends, sheet defaults, inline boxes, sticky boxes at rest. FREEDOM_BIN names another
 * binary, to see a case fail without its fix. */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <cmocka.h>

#define PAGE_FILE "__freedom_flow.html"
#define OUT_FILE  "__freedom_flow.txt"

typedef struct flow_case { const char *name, *css, *body, *want[4]; } flow_case;

static void check(const flow_case *c, size_t n) {
    const char *bin = getenv("FREEDOM_BIN");
    char cmd[512], out[8192];
    (void)snprintf(cmd, sizeof cmd, "%s --author-css --dump-layout " PAGE_FILE " >" OUT_FILE " 2>/dev/null",
                   bin != NULL ? bin : "./build/freedom");
    for (size_t i = 0; i < n; ++i) {
        FILE *f = fopen(PAGE_FILE, "w");
        assert_non_null(f);
        fprintf(f, "<!DOCTYPE html><meta charset=utf-8><style>body{margin:0;font:16px/20px sans-serif}p{margin:0}"
                   "%s</style>%s", c[i].css, c[i].body);
        fclose(f);
        assert_int_equal(system(cmd), 0);
        assert_non_null(f = fopen(OUT_FILE, "r"));
        out[fread(out, 1, sizeof out - 1, f)] = '\0';
        fclose(f);
        for (size_t k = 0; k < 4 && c[i].want[k] != NULL; ++k)
            if (strstr(out, c[i].want[k]) == NULL) fail_msg("%s: no \"%s\" in\n%s", c[i].name, c[i].want[k], out);
    }
    unlink(PAGE_FILE);
    unlink(OUT_FILE);
}

static void test_generated_boxes_are_items(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "a ::before takes its place", ".f{display:flex}.f::before{content:'';width:30px;height:20px}p{width:50px}",
          "<div class=f><p>x</p></div>", { "x_off=30.0 w=50.0" } },
        { "an empty ::after counts among the gaps", ".f{display:flex;justify-content:space-between;width:300px}"
          ".f::after{content:'';display:table;clear:both}p{width:50px}", "<div class=f><p>x</p><p>y</p></div>",
          { "x_off=149.5 w=50.0" } },
        { "a clearfix of a block is nothing", ".f::after{content:'';display:table;clear:both}",
          "<div class=f><p>x</p></div><p>y</p>", { "total_h=40.0", "nrow=2" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_boxes_of_no_height(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "height:0", ".z{height:0;overflow:hidden}", "<div class=z><p>x</p></div><p>after</p>", { "total_h=20.0" } },
        { "max-height:0", ".z{max-height:0;overflow:hidden}", "<div class=z><p>x</p></div><p>after</p>",
          { "total_h=20.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_sheet_defaults(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "the legend sits on the border", "fieldset{margin:0;border:2px solid red;padding:10px}legend{padding:0}"
          "div{background:#cfc}", "<fieldset><legend>Legend</legend><div>body</div></fieldset>",
          { "total_h=62.0", "row[0] top=0.0 h=20.0 x_off=12.0", "row[1] top=30.0 h=20.0 x_off=12.0" } },
        { "lists", "ul,dl,dd,li{background:#cfc}", "<ul><li>x<ul><li>y</ul></ul><dl><dt>t<dd>d</dl>",
          { "x=0.0 top=16.0 w=1000.0 h=40.0", "x=80.0 top=36.0 w=920.0 h=20.0", "x=0.0 top=72.0 w=1000.0 h=40.0",
            "x=40.0 top=92.0 w=960.0 h=20.0" } },
        { "quotes and figures", "blockquote,figure{background:#cfc}", "<blockquote>q</blockquote><figure>f</figure>",
          { "x=40.0 top=16.0 w=920.0 h=20.0", "x=40.0 top=52.0 w=920.0 h=20.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_calc_values(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "a line-height that is a number", ".a{font-size:15px;line-height:calc((13 + 17)/15);background:#cfc}",
          "<div class=a>line</div>", { "top=0.0 w=1000.0 h=30.0" } },
        { "a float as wide as the rest", ".w{float:left;width:calc(100% - 150px);background:#cfc}"
          ".s{float:right;width:150px;background:#fcc}", "<div class=w>main</div><div class=s>side</div>",
          { "x=0.0 top=0.0 w=850.0 h=20.0", "x=850.0 top=0.0 w=150.0 h=20.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_grid_columns(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "a form of labels and fields", ".g{display:grid;grid-template-columns:minmax(10rem,min-content) 1fr;"
          "column-gap:16px}p{background:#cfc}", "<div class=g><p>E-mail or Username</p><p>a</p></div>",
          { "x=0.0 top=0.0 w=160.0 h=20.0", "x=176.0 top=0.0 w=824.0 h=20.0" } },
        { "calc() of a percentage", ".g{display:grid;grid-template-columns:calc(100% - 300px - 1rem) 300px}"
          "p{background:#cfc}", "<div class=g><p>a</p><p>b</p></div>", { "x=0.0 top=0.0 w=684.0", "x=684.0 top=0.0 w=300.0" } },
        { "implicit columns", ".g{display:grid;grid-auto-flow:column;grid-auto-columns:200px;column-gap:10px}"
          "p{background:#cfc}", "<div class=g><p>a</p><p>b</p></div>", { "x=210.0 top=0.0 w=200.0" } },
        { "column flow fills its rows", ".g{display:grid;grid-auto-flow:column;grid-template-rows:auto auto;"
          "column-gap:10px;grid-auto-columns:100px}p{background:#cfc}", "<div class=g><p>a</p><p>b</p><p>c</p></div>",
          { "x=0.0 top=20.0 w=100.0", "x=110.0 top=0.0 w=100.0" } },
        { "column-gap opens no row", ".g{display:grid;grid-template-columns:1fr;column-gap:30px}",
          "<div class=g><p>a</p><p>b</p></div>", { "total_h=40.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_line_height_in_em_is_inherited_as_a_length(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "em", "div{line-height:1.5em}p{font-size:32px}", "<div><p>x</p></div>", { "total_h=24.0" } },
        { "percent in the shorthand", "div{font:10px/300% sans-serif}p{font-size:20px}", "<div><p>x</p></div>",
          { "total_h=30.0" } },
        { "a number is not", "div{line-height:1.5}p{font-size:32px}", "<div><p>x</p></div>", { "total_h=48.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_inline_boxes(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "an inline-flex of text shares its line", ".t{display:inline-flex;align-items:center;height:30px;"
          "background:#cfc}", "<div>a <span class=t>pill</span> b</div>", { "nrow=1", "total_h=30.0" } },
        { "an inline box goes on in the next line", "div{width:120px}span{background:#cfc;border:1px solid red;"
          "padding:0 5px}", "<div><span>several words that wrap here</span></div>", { "nbox=3 nrow=2", "x=0.0 top=17.5" } },
        { "an item is as wide as its inline boxes", ".f{display:flex}span{background:#cfc;padding:0 10px;"
          "margin-right:6px}", "<div class=f><div><span>one</span><span>two</span></div><div>z</div></div>",
          { "row[0] top=0.0 h=20.0 x_off=0.0 w=108.7", "x_off=108.7" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_buttons_and_paragraphs(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "a block button is as wide as its text", "button{display:block;width:auto;padding:0;border:0;font:inherit}",
          "<button>Join</button>", { "x=0.0 top=0.0 w=28." } },
        { "an unset border is none", "button{border:var(--nope);padding:0;font:inherit;background:#cfc}",
          "<button>Join</button>", { "w=28.1 h=20.0" } },
        { "the paragraph's margin is not the button's", "p{margin:10px 0}a{display:inline-block;background:#cfc}",
          "<p><a>Join</a></p>", { "top=10.0 w=28." } },
        { "nor the sheet's", "p{margin:revert}a{display:inline-block;background:#cfc}", "<p><a>Join</a></p>",
          { "top=16.0 w=28." } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_sticky_rests_in_the_flow(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "insets do not move it", "div{height:100px}p{position:sticky;background:#cfc}.a{top:-60px}.b{top:10px;left:20px}",
          "<div>h</div><p class=a>s</p><p class=b>u</p>",
          { "x=0.0 top=100.0 w=1000.0 h=20.0", "x=0.0 top=120.0 w=1000.0 h=20.0", "total_h=140.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

#define FLOATED ".f{float:right;width:200px;height:60px;background:#fcc}"

static void test_contexts_beside_a_float(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "a table that fits", FLOATED "table{border-spacing:0;background:#cfc}td{padding:0;width:50px}",
          "<div class=f></div><table><tr><td>a</table><p>x</p>",
          { "x=0.0 top=0.0 w=50.0 h=20.0", "row[1] top=20.0", "total_h=60.0" } },
        { "a table that does not", FLOATED "table{border-spacing:0;width:100%;background:#cfc}td{padding:0}",
          "<div class=f></div><table><tr><td>a</table>", { "x=0.0 top=60.0 w=1000.0 h=20.0" } },
        { "a flex container", FLOATED ".x{display:flex;background:#cfc}", "<div class=f></div><div class=x>a</div>",
          { "x=0.0 top=0.0 w=800.0 h=20.0" } },
        { "a scroll container", FLOATED ".x{overflow:hidden;background:#cfc}",
          "<div class=f></div><div class=x>a</div>", { "x=0.0 top=0.0 w=800.0 h=20.0" } },
        { "one too wide", FLOATED ".x{overflow:hidden;width:900px;background:#cfc}",
          "<div class=f></div><div class=x>a</div>", { "x=0.0 top=60.0 w=900.0 h=20.0" } },
        { "its content clears its own floats only", FLOATED ".x{overflow:hidden;width:300px;background:#cfc}"
          ".i{clear:both}", "<div class=f></div><div class=x><div class=i>a</div></div>",
          { "x=0.0 top=0.0 w=300.0 h=20.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_floated_elements(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "an inline one takes no margin of its block", "a{float:left;background:#cfc;padding:2px 9px}",
          "<p style='margin:16px 0'><a>Btn</a></p>", { "x=0.0 top=16.0 w=44.1 h=24.0" } },
        { "a table is as wide as its columns", "table{float:left;border-spacing:0;background:#cfc}"
          "td{padding:0 4px;width:50px}", "<table><tr><td>a<td>b</table>", { "x=0.0 top=0.0 w=116.0 h=20.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_captions(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "outside the frame", "table{border-spacing:0;background:#cfc;width:200px}td{padding:0}",
          "<table><caption>c</caption><tr><td>a</table>",
          { "x=0.0 top=20.0 w=200.0 h=20.0", "x=0.0 top=0.0 w=200.0 h=20.0", "total_h=40.0" } },
        { "below it", "table{border-spacing:0;background:#cfc;width:200px;caption-side:bottom}td{padding:0}",
          "<table><caption>c</caption><tr><td>a</table>",
          { "row[0] top=20.0 h=20.0", "row[1] top=0.0 h=20.0", "total_h=40.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_language_and_alignment(void **state) {
    (void)state;
    static const flow_case T[] = {
        { ":lang() of an ancestor", "p:lang(es){margin-left:40px;background:#cfc}", "<div lang=es-AR><p>a</p></div>",
          { "x=40.0 top=0.0 w=960.0 h=20.0" } },
        { "a row does not shrink below its items", "div,ul{display:flex}ul{margin:0;padding:0}li{display:block;"
          "margin-right:8px;width:60px;background:#cfc}p{white-space:nowrap;width:2000px;flex-shrink:0}",
          "<div><nav><ul><li>a</li><li>b</li></ul></nav><p>x</p></div>", { "row[2] top=0.0 h=20.0 x_off=136.0" } },
        { "an svg wider than its column", ".n{width:50px}svg{display:block}",
          "<div class=n><svg width=200 height=40></svg></div><p>x</p>", { "h=40.0 x_off=0.0 w=200.0", "total_h=60.0" } },
        { "empty atoms in the middle", "span{display:inline-block;vertical-align:middle;background:#cfc;width:20px;"
          "height:20px}.b{height:60px}", "<div><span class=b></span><span></span></div>",
          { "x=20.0 top=20.0 w=20.0 h=20.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_empty_blocks_and_ceilings(void **state) {
    (void)state;
#define EMPTY_ "<div class=h>h</div><div class=p><div class=n></div>"
#define ECSS_ ".h{height:40px}.p{padding:0 24px}.n{margin:24px 0}.m{background:#fff}"
    static const flow_case T[] = {
        { "an empty first child", ECSS_, EMPTY_ "<div class=m>x</div></div>", { "x=24.0 top=64.0 w=952.0 h=20.0" } },
        { "two of them", ECSS_ ".o{margin:10px 0 40px}", EMPTY_ "<div class=o></div><div class=m>x</div></div>",
          { "x=24.0 top=80.0 w=952.0 h=20.0" } },
        { "a negative margin after it", ECSS_ ".n{margin:24px 0 -10px}", EMPTY_ "<div class=m>x</div></div>",
          { "x=24.0 top=54.0 w=952.0 h=20.0" } },
        { "nothing but empty ones", ECSS_ ".p{margin:5px 0 7px}", EMPTY_ "</div><div class=m>x</div>",
          { "x=0.0 top=64.0 w=1000.0 h=20.0" } },
        { "a clearfix keeps margins apart", ".c{margin-top:50px;background:#eee}.c::before{content:' ';display:table}"
          ".w{margin-top:22px}", "<div class=c><div class=w>x</div></div>", { "row[0] top=72.0" } },
        { "max-width caps what the content asks for", ".o,.r{display:flex}.o{width:400px}.d{flex:1 1 300px;background:#ccf}"
          ".m{max-width:120px}i{white-space:nowrap}",
          "<div class=o><div><div class=r><div class=m><div class=r><i>one long item</i><i>two long item</i></div></div>"
          "</div></div><div class=d>x</div></div>", { "x=120.0 top=0.0 w=280.0 h=20.0" } },
        { "an absolute mark is no item", "ul{display:flex;justify-content:end;margin:0;padding:0}li{list-style:none;"
          "position:relative}a{display:inline-flex;width:32px;height:32px;background:#fcc}"
          "li::after{content:'';position:absolute;width:12px;height:12px;margin-left:50%;background:#36c}",
          "<ul><li><a>x</a></ul>", { "x=968.0 top=0.0 w=32.0 h=32.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_table_columns_and_rows(void **state) {
    (void)state;
#define TCSS_ "table{border-spacing:0}td{padding:0;background:#eef}.f{table-layout:fixed;width:600px}"
    static const flow_case T[] = {
        { "fixed columns ignore the content", TCSS_, "<table class=f><tr><td>averyveryverylongword<td>b<td>c</table>",
          { "x=0.0 top=0.0 w=200.0 h=20.0", "x=200.0 top=0.0 w=200.0 h=20.0" } },
        { "col widths", TCSS_, "<table class=f><col style=width:100px><col width=50%><col><tr><td>a<td>b<td>c</table>",
          { "x=100.0 top=0.0 w=300.0 h=20.0", "x=400.0 top=0.0 w=200.0 h=20.0" } },
        { "col widths of an auto table", TCSS_, "<table><colgroup><col width=150><col width=80></colgroup><tr><td>a<td>b"
          "</table>", { "x=150.0 top=0.0 w=80.0 h=20.0" } },
        { "an undecorated item stretches, not the box in it", ".r{display:flex}.t{height:60px}.b{display:inline-block;"
          "border:1px solid red;width:40px}", "<div class=r><div><form><input type=hidden> <a class=b>x</a></form></div>"
          "<div class=t>y</div></div>", { "x=0.0 top=0.0 w=42.0 h=22.0" } },
        { "an item with text around its inline boxes", ".r{display:flex}p{margin:0}a{padding:0 4px;background:#cfc}",
          "<div class=r><p>one <a>two</a> three</p></div>", { "row[0] top=0.0", "nrow=1" } },
        { "font-size 0 takes no room", ".z{font-size:0}b{font-size:16px;display:inline-block;background:#cfc;width:50px}",
          "<div class=z>hidden <b>a</b> <b>b</b></div>", { "w=50.0 h=20.0", "x=50." } },
        { "a cell fills a row that has a box", TCSS_ "tr{position:relative}.t{height:40px}",
          "<table class=f><tr><td><div class=t>a</div><td>b</table>",
          { "bid=4 x=300.0 top=0.0 w=300.0 h=40.0", "row[1] top=10.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_generated_boxes_are_items),
        cmocka_unit_test(test_boxes_of_no_height),
        cmocka_unit_test(test_sheet_defaults),
        cmocka_unit_test(test_calc_values),
        cmocka_unit_test(test_grid_columns),
        cmocka_unit_test(test_line_height_in_em_is_inherited_as_a_length),
        cmocka_unit_test(test_inline_boxes),
        cmocka_unit_test(test_buttons_and_paragraphs),
        cmocka_unit_test(test_sticky_rests_in_the_flow),
        cmocka_unit_test(test_contexts_beside_a_float),
        cmocka_unit_test(test_floated_elements),
        cmocka_unit_test(test_captions),
        cmocka_unit_test(test_language_and_alignment),
        cmocka_unit_test(test_empty_blocks_and_ceilings),
        cmocka_unit_test(test_table_columns_and_rows),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
