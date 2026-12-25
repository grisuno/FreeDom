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

static void test_an_item_holds_its_floats(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "a flex item", ".x{display:flex}.i{background:#cfc;width:300px}.f{float:left;width:80px;height:50px}",
          "<div class=x><div class=i><div class=f></div>a</div></div><p>after</p>",
          { "x=0.0 top=0.0 w=300.0 h=50.0", "total_h=70.0" } },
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
        { "a rowspan pushes the next row's cells", TCSS_ "td{width:50px}", "<table><tr><td rowspan=2>a<td>b<tr><td>c</table>",
          { "bid=0 x=0.0 top=0.0 w=50.0 h=40.0", "x=50.0 top=20.0 w=50.0 h=20.0" } },
        { "a colspan ends with the table", TCSS_ "td{width:50px}", "<table><tr><td colspan=9>a<tr><td>b<td>c</table>",
          { "bid=0 x=0.0 top=0.0 w=100.0 h=20.0", "x=50.0 top=20.0 w=50.0 h=20.0" } },
        { "table{display:block} is a block", TCSS_ "table{display:block;background:#cfc}td{width:50px}",
          "<table><tr><td><i>a</i><td><b>b</b></table>", { "w=1000.0 h=20.0", "x=50.0 top=0.0 w=50.0 h=20.0" } },
        { "a small text sits on a full line", "p{margin:0;background:#cfc;font-size:40px;line-height:50px}i{font-size:10px;line-height:12px}",
          "<p><i>a</i></p>", { "top=0.0 w=1000.0 h=50.0", "nrow=1" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_store_page_details(void **state) {
    (void)state;
#define PIC_ "<img src=\"data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='200' height='228'/%3E\">"
    static const flow_case T[] = {
        { "links that are inline blocks share the line of their text", "a{display:inline-block;width:60px;background:#cfc}",
          "<p><a href=x>a</a> and <a href=y>b</a></p>", { "nrow=1" } },
        { "a heading whose link is on the next source line", "h2{margin:20px 0;font-size:16px}", "<h2>\n <a href=x>a</a></h2>",
          { "row[0] top=20.0" } },
        { "text that overflows an atom of declared width", ".f{width:200px;white-space:nowrap}i{display:inline-block;"
          "width:14px;height:14px}h2{margin:0;font-size:16px}", "<h2 class=f><a href=x>Hamburg is replacing</a> <i>(tagesschau.de)"
          "</i></h2>", { "nrow=1" } },
        { "justify-self of an item that holds a field", "div,form{box-sizing:border-box}.g{display:grid;grid-template-columns:"
          "200px 1fr}.z{justify-self:end;width:100%;max-width:284px;background:#cfc}input{width:100%;box-sizing:border-box}",
          "<div class=g><p>x</p><form class=z><input></form></div>", { "x=716.0 top=0.0 w=284.0" } },
        { "a min-content column", ".g{display:grid;grid-template-columns:auto auto}.k{justify-self:end;width:min-content;"
          "background:#fd8}.b{width:450px;height:20px;background:#06f}", "<div class=g><p>x</p><div class=k><div class=b></div>"
          "<p>Scan the QR code to open this extension in Firefox for Android, or type its address by hand</p></div></div>",
          { "x=550.0 top=0.0 w=450.0 h=60.0" } },
        { "min-width of a picture sized in percent", ".q,.w{display:flex}.q{width:450px;background:#def}img{width:100%;min-width:200px}",
          "<div class=q><p>Scan the QR code to open this extension in Firefox for Android</p><div class=w><div>" PIC_ "</div></div></div>",
          { "x_off=250.0 w=200.0" } },
        { "a centred field keeps its right padding on the line", "div{width:460px;text-align:center}input{width:100%;height:56px;"
          "box-sizing:border-box;border:1px solid;padding:0 43px 0 16px}", "<div><input></div>", { "x=0.0 top=0.0 w=460.0 h=56.0" } },
        { "the text of a tall field is centred between its paddings", "input{height:56px;box-sizing:border-box;border:1px solid;"
          "font:17px sans-serif}.p{padding:18px 0 0}.n{padding:0}", "<input class=n><input class=p>",
          { "top=9.0 w=218.0 h=56.0", "row[0] top=0.0 h=65.0" } },
        /* sixteen levels were tracked: the outer box closed and opened again, with its height, at every step */
#define D4_ "<div class=d><div class=d><div class=d><div class=d>"
#define E4_ "</div></div></div></div>"
        { "boxes nested twenty-one deep", "p{margin:0}.m{min-height:300px;background:#eee}.d{background:#def}",
          "<div class=m>" D4_ D4_ D4_ D4_ D4_ "<p>a</p><p>b</p>" E4_ "<p>c</p>" E4_ E4_ E4_ E4_ "</div>", { "total_h=300.0", "nbox=21" } },
        { "boxes nested past what is tracked", "p{margin:0}.m{min-height:300px;background:#eee}.d{background:#def}",
          "<div class=m>" D4_ D4_ D4_ D4_ D4_ D4_ D4_ D4_ D4_ D4_ D4_ D4_ D4_ D4_ D4_ D4_ D4_ "<p>a</p><p>b</p>", { "total_h=300.0", "nbox=64" } },
        /* hCaptcha's checkbox: the cell, not what it holds, is what the row stretches */
        { "a cell centres the sized block it holds", ".t{display:table;height:74px}.c{display:table-cell;vertical-align:middle}"
          ".b{width:30px;height:30px;margin:0 15px;background:#ccc}", "<div class=t><div class=c><div class=b></div></div></div>",
          { "x=15.0 top=22.0 w=30.0 h=30.0", "x=0.0 top=0.0 w=60.0 h=74.0" } },
        { "a max-content width holds the margins inside", ".i{display:inline-block;background:#eee}.b{margin:0 15px;width:30px;"
          "background:#ccc}", "<div class=i><div class=b>a</div></div>", { "w=60.0" } },
        { "the button under a form's last field keeps the field's margin", ".x{display:flex}.c{background:#eee}"
          ".f{margin:16px 0}", "<div class=x><form class=c><div class=f><input></div><button>n</button>\n</form></div>",
          { "top=16.0 w=180.0 h=25.0", "top=57.0 w=20.0 h=25.0" } },
        { "an out-of-flow label leaves its field's margins behind", ".f{position:relative;margin:16px 0}"
          "span{position:absolute;left:0;top:0;background:#fff}", "<div class=f><input><span>L</span></div>", { "y=16.0 w=8.4 h=20.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_atoms_alone_and_ratio_items(void **state) {
    (void)state;
    static const flow_case T[] = {
        { "the margins of a lone inline-block stay inside its block",
          ".a{background:#eee;margin-bottom:9px}.i{display:inline-block;background:#ccf;margin:25px 10px 15px}",
          "<div class=a><p class=i>x</p><div>d</div></div><div class=a>e</div>",
          { "x=0.0 top=0.0 w=1000.0 h=80.0", "x=10.0 top=25.0", "x=0.0 top=89.0 w=1000.0 h=20.0" } },
        { "an item is as tall as its aspect-ratio says", ".f{display:flex;width:600px}.t{width:70%;background:#eee}"
          ".q{width:30%;aspect-ratio:1/1;background:#ccf}", "<div class=f><p class=t>x</p><div class=q></div></div><p>y</p>",
          { "x=0.0 top=0.0 w=420.0 h=180.0", "x=420.0 top=0.0 w=180.0 h=180.0", "total_h=200.0" } },
        { "a template and a datalist are no items", ".f{display:flex;justify-content:space-between;width:300px}"
          "p{width:50px;background:#eee}", "<div class=f><p>x</p><p>y</p><template>t</template><datalist></datalist></div>",
          { "x=250.0 top=0.0 w=50.0 h=20.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_floats_met_in_a_line(void **state) {
    (void)state;
    static const char CSS[] = ".a{width:600px;background:#eee;overflow:hidden}.r{float:right;background:#fcc;width:24px}"
                              ".l{float:left;background:#cfc;width:18px}";
    static const flow_case T[] = {
        { "a float after text goes beside its line", CSS, "<div class=a>x<div class=r>dd</div></div>",
          { "x=0.0 top=0.0 w=600.0 h=20.0", "x=576.0 top=0.0 w=24.0 h=20.0" } },
        { "the text after it stays on the line", CSS, "<div class=a>x<div class=l>dd</div> y</div>",
          { "total_h=20.0", "x=0.0 top=0.0 w=18.0" } },
        { "several pack from the edge", CSS, "<div class=a>x<div class=r>a</div><div class=r>b</div>y</div>",
          { "total_h=20.0", "x=576.0 top=0.0", "x=552.0 top=0.0" } },
        { "a block ends the line first", CSS, "<div class=a><p>x</p><div class=r>a</div>y</div>",
          { "x=576.0 top=20.0", "total_h=40.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_floats_inside_a_flex_item(void **state) {
    (void)state;
    static const char CSS[] = "*{box-sizing:border-box}.f{display:flex;width:600px}.c{flex:0 0 100%;background:#eee}"
        "h4{margin:0 0 10px;font:inherit}.t{margin-bottom:12px;position:relative;background:#ddd}"
        ".i{float:right;margin-top:-30px;background:#cfc}.b{display:inline-block;width:80px;background:#fcc}"
        ".v{display:inline-block;width:100%;margin:25px 10px;background:#ccf}";
    static const flow_case T[] = {
        { "its margin pulls it over the block before, whose own margin stays",
          CSS, "<div class=f><section class=c><div class=t><h4>x</h4><div class=i><a class=b>y</a></div></div>"
               "<p>z</p></section></div>",
          { "x=0.0 top=0.0 w=600.0 h=20.0", "x=520.0 top=0.0 w=80.0 h=20.0", "total_h=52.0" } },
        { "a full-width inline-block overflows by its margins", CSS,
          "<div class=f><section class=c><p class=v>z</p></section></div>", { "x=10.0 top=25.0 w=600.0 h=20.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_empty_atoms_and_static_positions(void **state) {
    (void)state;
    static const char CSS[] = ".f{font:14px/20px sans-serif}.b{display:inline-block;width:120px;height:30px}"
        ".c{width:200px;text-align:center;background:#eee}.w{display:inline-block;position:relative;width:120px;"
        "height:30px}.a{position:absolute;inset:0}.i{display:block;width:100%;height:100%;background:red}"
        ".k{font-size:20px;line-height:1.5;height:calc(1lh + 4px);background:#cfc}"
        ".s::after{content:'';position:absolute;width:16px;height:16px;background:red}"
        ".g{display:grid;grid-template-columns:100px 1fr}.l{float:left;width:700px}";
    static const flow_case T[] = {
        { "the strut of the line under an empty inline-block", CSS, "<div class=f><span class=b></span></div><p>y</p>",
          { "row[0] top=35.0" } },
        { "and text-align moves it", CSS, "<div class='f c'><span class=b></span></div>",
          { "w=200.0 h=35.0", "x=40.0 top=0.0 w=120.0 h=30.0" } },
        { "margins outside an absolute box stay outside", CSS,
          "<blockquote>T <span class=w><a class=a><span class=i></span></a></span></blockquote>",
          { "bid=1 x=53.0 top=16.0 w=120.0 h=30.0", "bid=2 x=53.0 top=16.0 w=120.0 h=30.0" } },
        { "lh inside calc()", CSS, "<div class=k></div>", { "w=1000.0 h=34.0" } },
        { "a bare <audio> is not rendered", CSS, "<p>x</p><audio></audio><p>y</p>", { "total_h=40.0" } },
        { "an absolute ::after stays after its text", CSS, "<p>text <a class=s>link</a> more</p>",
          { "x=59.6 y=0.0 w=16.0 h=16.0" } },
        { "in a grid item", CSS, "<div class=g><i></i><p>text <a class=s>link</a> more</p></div>",
          { "x=159.6 y=0.0 w=16.0 h=16.0" } },
        { "in a float", CSS, "<div class=l><p>text <a class=s>link</a> more</p></div>",
          { "x=59.6 y=0.0 w=16.0 h=16.0" } },
    };
    check(T, sizeof T / sizeof *T);
}

static void test_the_page_reaches_what_a_transform_moves(void **state) {
    (void)state;
    static const char CSS[] = "div{width:60px;height:40px;background:red}.h{overflow:hidden;position:relative}"
        ".a{position:absolute}";
    static const flow_case T[] = {
        { "down", CSS, "<div style='transform:translateY(100px)'></div>", { "total_h=140.0" } },
        { "inside a box that cuts", CSS, "<div class=h><div style='transform:translateY(400px)'></div></div>",
          { "total_h=40.0" } },
        { "an absolute box, up", CSS, "<div class=a style='top:300px;transform:translateY(-100%)'></div>",
          { "total_h=300.0" } },
        { "and turned", CSS, "<div class=a style='top:200px;transform:translateY(200%) rotate(45deg)'></div>",
          { "total_h=335.4" } },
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
        cmocka_unit_test(test_an_item_holds_its_floats),
        cmocka_unit_test(test_floated_elements),
        cmocka_unit_test(test_captions),
        cmocka_unit_test(test_language_and_alignment),
        cmocka_unit_test(test_empty_blocks_and_ceilings),
        cmocka_unit_test(test_table_columns_and_rows),
        cmocka_unit_test(test_store_page_details),
        cmocka_unit_test(test_atoms_alone_and_ratio_items),
        cmocka_unit_test(test_floats_met_in_a_line),
        cmocka_unit_test(test_floats_inside_a_flex_item),
        cmocka_unit_test(test_empty_atoms_and_static_positions),
        cmocka_unit_test(test_the_page_reaches_what_a_transform_moves),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
