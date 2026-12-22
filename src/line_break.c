/* line_break.c - see line_break.h and spec/line_break.md. */
#include "line_break.h"

#include <string.h>

/* The UAX 14 classes the rules below tell apart. Everything unlisted is AL. */
enum {
    AL, BA, HY, B2, SY, EX, IS, NU, PR, PO, OP, CP, CL, QU, IN, GL, WJ, ZW, CM, ZWJ,
    ID, NS, SA, RI, EB, EM, HL, SHY
};

typedef struct { uint32_t lo, hi; unsigned char c; } lbk_range;

/* Sorted by lo. ASCII is lbk_ascii's. */
static const lbk_range k_ranges[] = {
    { 0x00A0, 0x00A0, GL }, { 0x00A1, 0x00A1, OP }, { 0x00A2, 0x00A2, PO }, { 0x00A3, 0x00A5, PR },
    { 0x00AB, 0x00AB, QU }, { 0x00AD, 0x00AD, SHY }, { 0x00B0, 0x00B0, PO }, { 0x00B1, 0x00B1, PR },
    { 0x00B4, 0x00B4, AL }, { 0x00BB, 0x00BB, QU }, { 0x00BF, 0x00BF, OP },
    { 0x0300, 0x034E, CM }, { 0x034F, 0x034F, GL }, { 0x0350, 0x035B, CM }, { 0x035C, 0x0362, GL },
    { 0x0363, 0x036F, CM }, { 0x0483, 0x0489, CM }, { 0x058A, 0x058A, BA },
    { 0x0591, 0x05BD, CM }, { 0x05BE, 0x05BE, BA }, { 0x05BF, 0x05BF, CM }, { 0x05C1, 0x05C2, CM },
    { 0x05D0, 0x05F2, HL }, { 0x060C, 0x060D, IS }, { 0x0610, 0x061A, CM }, { 0x061B, 0x061B, EX },
    { 0x061E, 0x061F, EX }, { 0x064B, 0x065F, CM }, { 0x0660, 0x0669, NU }, { 0x066A, 0x066A, PO },
    { 0x066B, 0x066C, NU }, { 0x0670, 0x0670, CM }, { 0x06D4, 0x06D4, EX }, { 0x06D6, 0x06DC, CM },
    { 0x06DF, 0x06E4, CM }, { 0x06E7, 0x06E8, CM }, { 0x06EA, 0x06ED, CM }, { 0x06F0, 0x06F9, NU },
    { 0x0900, 0x0903, CM }, { 0x093A, 0x093C, CM }, { 0x093E, 0x094F, CM }, { 0x0951, 0x0957, CM },
    { 0x0962, 0x0963, CM }, { 0x0964, 0x0965, BA }, { 0x0966, 0x096F, NU },
    { 0x0981, 0x0983, CM }, { 0x09BC, 0x09BC, CM }, { 0x09BE, 0x09CD, CM }, { 0x09E6, 0x09EF, NU },
    { 0x0B82, 0x0B82, CM }, { 0x0BBE, 0x0BCD, CM }, { 0x0C00, 0x0C04, CM }, { 0x0C3E, 0x0C56, CM },
    { 0x0E01, 0x0E30, SA }, { 0x0E31, 0x0E31, CM }, { 0x0E32, 0x0E33, SA }, { 0x0E34, 0x0E3A, CM },
    { 0x0E3F, 0x0E3F, PR }, { 0x0E40, 0x0E46, SA }, { 0x0E47, 0x0E4E, CM }, { 0x0E50, 0x0E59, NU },
    { 0x0E5A, 0x0E5B, BA }, { 0x0E81, 0x0EB0, SA }, { 0x0EB1, 0x0EB1, CM }, { 0x0EB2, 0x0EB3, SA },
    { 0x0EB4, 0x0EBC, CM }, { 0x0EBD, 0x0EC6, SA }, { 0x0EC8, 0x0ECE, CM }, { 0x0ED0, 0x0ED9, NU },
    { 0x0F0B, 0x0F0B, BA }, { 0x0F71, 0x0F84, CM }, { 0x1000, 0x102A, SA }, { 0x102B, 0x103E, CM },
    { 0x1100, 0x11FF, ID }, { 0x1680, 0x1680, BA }, { 0x1780, 0x17B3, SA }, { 0x17B4, 0x17D3, CM },
    { 0x1AB0, 0x1AFF, CM }, { 0x1DC0, 0x1DFF, CM },
    { 0x2000, 0x2006, BA }, { 0x2007, 0x2007, GL }, { 0x2008, 0x200A, BA }, { 0x200B, 0x200B, ZW },
    { 0x200C, 0x200C, CM }, { 0x200D, 0x200D, ZWJ }, { 0x200E, 0x200F, CM }, { 0x2010, 0x2010, BA },
    { 0x2011, 0x2011, GL }, { 0x2012, 0x2013, BA }, { 0x2014, 0x2014, B2 }, { 0x2018, 0x2019, QU },
    { 0x201A, 0x201A, OP }, { 0x201B, 0x201D, QU }, { 0x201E, 0x201E, OP }, { 0x201F, 0x201F, QU },
    { 0x2024, 0x2026, IN }, { 0x2027, 0x2027, BA }, { 0x202A, 0x202E, CM }, { 0x202F, 0x202F, GL },
    { 0x2030, 0x2037, PO }, { 0x2039, 0x203A, QU }, { 0x203C, 0x203D, NS }, { 0x2044, 0x2044, IS },
    { 0x2045, 0x2045, OP }, { 0x2046, 0x2046, CL }, { 0x2047, 0x2049, NS }, { 0x2056, 0x2056, BA },
    { 0x2058, 0x205B, BA }, { 0x205D, 0x205F, BA }, { 0x2060, 0x2060, WJ }, { 0x2066, 0x206F, CM },
    { 0x207D, 0x207D, OP }, { 0x207E, 0x207E, CL }, { 0x208D, 0x208D, OP }, { 0x208E, 0x208E, CL },
    { 0x20A0, 0x20A6, PR }, { 0x20A7, 0x20A7, PO }, { 0x20A8, 0x20B5, PR }, { 0x20B6, 0x20B6, PO },
    { 0x20B7, 0x20BA, PR }, { 0x20BB, 0x20BB, PO }, { 0x20BC, 0x20BD, PR }, { 0x20BE, 0x20BE, PO },
    { 0x20BF, 0x20CF, PR }, { 0x20D0, 0x20F0, CM }, { 0x2103, 0x2103, PO }, { 0x2109, 0x2109, PO },
    { 0x2116, 0x2116, PR }, { 0x2212, 0x2213, PR }, { 0x231A, 0x231B, ID }, { 0x23F0, 0x23F3, ID },
    { 0x2329, 0x2329, OP }, { 0x232A, 0x232A, CL }, { 0x2600, 0x2603, ID }, { 0x2614, 0x2615, ID },
    { 0x2618, 0x2618, ID }, { 0x261A, 0x261C, ID }, { 0x261D, 0x261D, EB }, { 0x261E, 0x261F, ID },
    { 0x2639, 0x263B, ID }, { 0x2668, 0x2668, ID }, { 0x267F, 0x267F, ID }, { 0x26BD, 0x26C8, ID },
    { 0x26CD, 0x26CD, ID }, { 0x26CF, 0x26D1, ID }, { 0x26D3, 0x26D4, ID }, { 0x26D8, 0x26D9, ID },
    { 0x26DC, 0x26DC, ID }, { 0x26DF, 0x26E1, ID }, { 0x26EA, 0x26EA, ID }, { 0x26F1, 0x26F5, ID },
    { 0x26F7, 0x26F8, ID }, { 0x26F9, 0x26F9, EB }, { 0x26FA, 0x26FA, ID }, { 0x26FD, 0x2704, ID },
    { 0x2708, 0x2709, ID }, { 0x270A, 0x270D, EB }, { 0x275B, 0x2760, QU }, { 0x2762, 0x2763, EX },
    { 0x2764, 0x2764, ID }, { 0x2768, 0x2768, OP }, { 0x2769, 0x2769, CL }, { 0x27E6, 0x27E6, OP },
    { 0x27E7, 0x27E7, CL }, { 0x27E8, 0x27E8, OP }, { 0x27E9, 0x27E9, CL }, { 0x2CEF, 0x2CF1, CM },
    { 0x2DE0, 0x2DFF, CM }, { 0x2E17, 0x2E17, BA }, { 0x2E3A, 0x2E3B, B2 },
    { 0x2E80, 0x2FFF, ID }, { 0x3000, 0x3000, BA }, { 0x3001, 0x3002, CL }, { 0x3003, 0x3004, ID },
    { 0x3005, 0x3005, NS }, { 0x3006, 0x3007, ID }, { 0x3008, 0x3008, OP }, { 0x3009, 0x3009, CL },
    { 0x300A, 0x300A, OP }, { 0x300B, 0x300B, CL }, { 0x300C, 0x300C, OP }, { 0x300D, 0x300D, CL },
    { 0x300E, 0x300E, OP }, { 0x300F, 0x300F, CL }, { 0x3010, 0x3010, OP }, { 0x3011, 0x3011, CL },
    { 0x3012, 0x3013, ID }, { 0x3014, 0x3014, OP }, { 0x3015, 0x3015, CL }, { 0x3016, 0x3016, OP },
    { 0x3017, 0x3017, CL }, { 0x3018, 0x3018, OP }, { 0x3019, 0x3019, CL }, { 0x301A, 0x301A, OP },
    { 0x301B, 0x301B, CL }, { 0x301C, 0x301C, NS }, { 0x301D, 0x301D, OP }, { 0x301E, 0x301F, CL },
    { 0x3020, 0x3029, ID }, { 0x302A, 0x302F, CM }, { 0x3030, 0x3034, ID }, { 0x3035, 0x3035, CM },
    { 0x3036, 0x303A, ID }, { 0x303B, 0x303C, NS }, { 0x303D, 0x303F, ID },
    { 0x3041, 0x3041, NS }, { 0x3042, 0x3042, ID }, { 0x3043, 0x3043, NS }, { 0x3044, 0x3044, ID },
    { 0x3045, 0x3045, NS }, { 0x3046, 0x3046, ID }, { 0x3047, 0x3047, NS }, { 0x3048, 0x3048, ID },
    { 0x3049, 0x3049, NS }, { 0x304A, 0x3062, ID }, { 0x3063, 0x3063, NS }, { 0x3064, 0x3082, ID },
    { 0x3083, 0x3083, NS }, { 0x3084, 0x3084, ID }, { 0x3085, 0x3085, NS }, { 0x3086, 0x3086, ID },
    { 0x3087, 0x3087, NS }, { 0x3088, 0x308D, ID }, { 0x308E, 0x308E, NS }, { 0x308F, 0x3094, ID },
    { 0x3095, 0x3096, NS }, { 0x3099, 0x309A, CM }, { 0x309B, 0x309E, NS }, { 0x309F, 0x309F, ID },
    { 0x30A0, 0x30A1, NS }, { 0x30A2, 0x30A2, ID }, { 0x30A3, 0x30A3, NS }, { 0x30A4, 0x30A4, ID },
    { 0x30A5, 0x30A5, NS }, { 0x30A6, 0x30A6, ID }, { 0x30A7, 0x30A7, NS }, { 0x30A8, 0x30A8, ID },
    { 0x30A9, 0x30A9, NS }, { 0x30AA, 0x30C2, ID }, { 0x30C3, 0x30C3, NS }, { 0x30C4, 0x30E2, ID },
    { 0x30E3, 0x30E3, NS }, { 0x30E4, 0x30E4, ID }, { 0x30E5, 0x30E5, NS }, { 0x30E6, 0x30E6, ID },
    { 0x30E7, 0x30E7, NS }, { 0x30E8, 0x30ED, ID }, { 0x30EE, 0x30EE, NS }, { 0x30EF, 0x30F4, ID },
    { 0x30F5, 0x30F6, NS }, { 0x30F7, 0x30FA, ID }, { 0x30FB, 0x30FE, NS }, { 0x30FF, 0x31EF, ID },
    { 0x31F0, 0x31FF, NS }, { 0x3200, 0x4DBF, ID }, { 0x4E00, 0xA014, ID }, { 0xA015, 0xA015, NS },
    { 0xA016, 0xA4CF, ID }, { 0xA960, 0xA97C, ID }, { 0xAC00, 0xD7FB, ID }, { 0xF900, 0xFAFF, ID },
    { 0xFE00, 0xFE0F, CM }, { 0xFE10, 0xFE10, IS }, { 0xFE11, 0xFE12, CL }, { 0xFE13, 0xFE14, IS },
    { 0xFE15, 0xFE16, EX }, { 0xFE17, 0xFE17, OP }, { 0xFE18, 0xFE18, CL }, { 0xFE19, 0xFE19, IN },
    { 0xFE20, 0xFE2F, CM }, { 0xFE30, 0xFE34, ID }, { 0xFE45, 0xFE46, ID }, { 0xFE49, 0xFE4F, ID },
    { 0xFE50, 0xFE50, CL }, { 0xFE51, 0xFE51, ID }, { 0xFE52, 0xFE52, CL }, { 0xFE54, 0xFE55, NS },
    { 0xFE56, 0xFE57, EX }, { 0xFE58, 0xFE58, ID }, { 0xFEFF, 0xFEFF, WJ },
    { 0xFF01, 0xFF01, EX }, { 0xFF02, 0xFF03, ID }, { 0xFF04, 0xFF04, PR }, { 0xFF05, 0xFF05, PO },
    { 0xFF06, 0xFF07, ID }, { 0xFF08, 0xFF08, OP }, { 0xFF09, 0xFF09, CL }, { 0xFF0A, 0xFF0B, ID },
    { 0xFF0C, 0xFF0C, CL }, { 0xFF0D, 0xFF0D, ID }, { 0xFF0E, 0xFF0E, CL }, { 0xFF0F, 0xFF19, ID },
    { 0xFF1A, 0xFF1B, NS }, { 0xFF1C, 0xFF1E, ID }, { 0xFF1F, 0xFF1F, EX }, { 0xFF20, 0xFF3A, ID },
    { 0xFF3B, 0xFF3B, OP }, { 0xFF3C, 0xFF3C, ID }, { 0xFF3D, 0xFF3D, CL }, { 0xFF3E, 0xFF5A, ID },
    { 0xFF5B, 0xFF5B, OP }, { 0xFF5C, 0xFF5C, ID }, { 0xFF5D, 0xFF5D, CL }, { 0xFF5E, 0xFF5E, ID },
    { 0xFF5F, 0xFF5F, OP }, { 0xFF60, 0xFF61, CL }, { 0xFF62, 0xFF62, OP }, { 0xFF63, 0xFF64, CL },
    { 0xFF65, 0xFF65, NS }, { 0xFF66, 0xFF66, ID }, { 0xFF67, 0xFF70, NS }, { 0xFF71, 0xFF9D, ID },
    { 0xFF9E, 0xFF9F, NS }, { 0xFFA0, 0xFFDC, ID }, { 0xFFE0, 0xFFE0, PO }, { 0xFFE1, 0xFFE1, PR },
    { 0xFFE2, 0xFFE4, ID }, { 0xFFE5, 0xFFE6, PR },
    { 0x16FE0, 0x18DFF, ID }, { 0x1AFF0, 0x1B2FF, ID }, { 0x1F000, 0x1F0FF, ID },
    { 0x1F10D, 0x1F10F, ID }, { 0x1F16D, 0x1F16F, ID }, { 0x1F1E6, 0x1F1FF, RI }, { 0x1F200, 0x1F384, ID },
    { 0x1F385, 0x1F385, EB }, { 0x1F386, 0x1F3C1, ID }, { 0x1F3C2, 0x1F3C4, EB }, { 0x1F3C5, 0x1F3C6, ID },
    { 0x1F3C7, 0x1F3C7, EB }, { 0x1F3C8, 0x1F3C9, ID }, { 0x1F3CA, 0x1F3CC, EB }, { 0x1F3CD, 0x1F3FA, ID },
    { 0x1F3FB, 0x1F3FF, EM }, { 0x1F400, 0x1F441, ID }, { 0x1F442, 0x1F443, EB }, { 0x1F444, 0x1F445, ID },
    { 0x1F446, 0x1F450, EB }, { 0x1F451, 0x1F465, ID }, { 0x1F466, 0x1F478, EB }, { 0x1F479, 0x1F47B, ID },
    { 0x1F47C, 0x1F47C, EB }, { 0x1F47D, 0x1F480, ID }, { 0x1F481, 0x1F483, EB }, { 0x1F484, 0x1F484, ID },
    { 0x1F485, 0x1F487, EB }, { 0x1F488, 0x1F4A9, ID }, { 0x1F4AA, 0x1F4AA, EB }, { 0x1F4AB, 0x1F573, ID },
    { 0x1F574, 0x1F575, EB }, { 0x1F576, 0x1F579, ID }, { 0x1F57A, 0x1F57A, EB }, { 0x1F57B, 0x1F58F, ID },
    { 0x1F590, 0x1F590, EB }, { 0x1F591, 0x1F594, ID }, { 0x1F595, 0x1F596, EB }, { 0x1F597, 0x1F644, ID },
    { 0x1F645, 0x1F647, EB }, { 0x1F648, 0x1F64A, ID }, { 0x1F64B, 0x1F64F, EB }, { 0x1F680, 0x1F6A2, ID },
    { 0x1F6A3, 0x1F6A3, EB }, { 0x1F6A4, 0x1F6B3, ID }, { 0x1F6B4, 0x1F6B6, EB }, { 0x1F6B7, 0x1F6FF, ID },
    { 0x1F774, 0x1F77F, ID }, { 0x1F7D5, 0x1F7FF, ID }, { 0x1F900, 0x1F90B, ID }, { 0x1F90C, 0x1F90C, EB },
    { 0x1F90D, 0x1F90E, ID }, { 0x1F90F, 0x1F90F, EB }, { 0x1F910, 0x1F917, ID }, { 0x1F918, 0x1F91F, EB },
    { 0x1F920, 0x1F925, ID }, { 0x1F926, 0x1F926, EB }, { 0x1F927, 0x1F92F, ID }, { 0x1F930, 0x1F939, EB },
    { 0x1F93A, 0x1F93B, ID }, { 0x1F93C, 0x1F93E, EB }, { 0x1F93F, 0x1FAFF, ID },
    { 0x20000, 0x3FFFD, ID }, { 0xE0000, 0xE0FFF, CM },
};

static int ascii_class(uint32_t c) {
    if (c >= '0' && c <= '9') return NU;
    switch (c) {
        case '-': return HY;
        case '/': return SY;
        case '?': case '!': return EX;
        case ':': case '.': case ',': case ';': return IS;
        case '%': return PO;
        case '$': case '+': case '\\': return PR;
        case '(': case '[': case '{': return OP;
        case ')': case ']': return CP;
        case '}': return CL;
        case '"': case '\'': return QU;
        case '|': case '\t': return BA;
        default: return AL;
    }
}

static int class_of(uint32_t c) {
    if (c < 0x80) return ascii_class(c);
    size_t lo = 0, hi = sizeof k_ranges / sizeof k_ranges[0];
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (c > k_ranges[mid].hi) lo = mid + 1;
        else if (c < k_ranges[mid].lo) hi = mid;
        else return k_ranges[mid].c;
    }
    return AL;
}

/* Decodes the code point at s[i]; a malformed byte is one U+FFFD. */
static uint32_t decode(const char *s, size_t n, size_t i, size_t *len) {
    const unsigned char *u = (const unsigned char *)s + i;
    size_t left = n - i, k = (u[0] < 0x80) ? 1 : (u[0] >= 0xF0 && u[0] < 0xF8) ? 4
                           : (u[0] >= 0xE0) ? 3 : (u[0] >= 0xC2) ? 2 : 0;
    *len = 1;
    if (k == 1) return u[0];
    if (k == 0 || k > left || u[0] >= 0xF8) return 0xFFFD;
    uint32_t c = u[0] & (0xFFu >> (k + 1));
    for (size_t j = 1; j < k; ++j) {
        if ((u[j] & 0xC0) != 0x80) return 0xFFFD;
        c = (c << 6) | (u[j] & 0x3Fu);
    }
    *len = k;
    return c;
}

/* lbk_iter.flags */
#define F_ZWJ    1   /* the last code point was a ZWJ: it joins what follows (LB8a) */
#define F_RI_ODD 2   /* an odd number of regional indicators so far (LB30a) */
#define F_WIDE   4   /* the last base is an East Asian wide opening or closing mark (LB30) */
#define F_NUM    8   /* inside a number: digits, then only SY and IS (LB25) */
#define F_LEAD  16   /* the last base is a South East Asian vowel written before its consonant */

static int is_wide(uint32_t c) { return c >= 0x2329 && c != 0x2768 && c != 0x2769 && !(c >= 0x27E6 && c <= 0x27E9); }
static int is_lead_vowel(uint32_t c) { return (c >= 0x0E40 && c <= 0x0E44) || (c >= 0x0EC0 && c <= 0x0EC4); }
static int is_letter(int c) { return c == AL || c == HL; }

/* May a line break between class a (with before the class before it) and class b, whose code point is cp? */
static int breaks(int before, int a, int b, int flags, uint32_t cp) {
    if (a == ZW || a == SHY) return b != ZW && b != SHY;
    if (b == ZW || (flags & F_ZWJ)) return 0;
    if (a == WJ || b == WJ || a == GL) return 0;
    if (b == GL) return a == BA || a == HY;
    if (b == CL || b == CP || b == EX || b == SY || b == IS) return 0;
    if (a == OP) return 0;
    if ((a == CL || a == CP) && b == NS) return 0;
    if (a == B2 && b == B2) return 0;
    if (a == QU || b == QU) return 0;
    if (b == BA || b == SHY || b == HY || b == NS) return 0;
    if (before == HL && (a == HY || a == BA) && b != HL) return 0;
    if (a == SY && b == HL) return 0;
    if (b == IN) return 0;
    if ((is_letter(a) && b == NU) || (a == NU && is_letter(b))) return 0;
    if (a == PR && (b == ID || b == EB || b == EM)) return 0;
    if ((a == ID || a == EB || a == EM) && b == PO) return 0;
    if ((a == PR || a == PO) && is_letter(b)) return 0;
    if (is_letter(a) && (b == PR || b == PO)) return 0;
    if (((flags & F_NUM) || a == CL || a == CP) && (b == PO || b == PR)) return 0;
    if ((a == PO || a == PR) && (b == OP || b == NU)) return 0;
    if ((a == IS || a == SY) && b == NU) return 0;
    if (a == HY && b == NU) return cp < 0x80 && (is_letter(before) || before == NU);
    if ((flags & F_NUM) && b == NU) return 0;
    if (is_letter(a) && is_letter(b)) return 0;
    if (a == IS && is_letter(b)) return 0;
    if ((is_letter(a) || a == NU) && b == OP && !is_wide(cp)) return 0;
    if (a == CP && !(flags & F_WIDE) && (is_letter(b) || b == NU)) return 0;
    if (a == RI && b == RI) return !(flags & F_RI_ODD);
    if (a == EB && b == EM) return 0;
    if (a == SA && b == SA) return !(flags & F_LEAD);
    if ((a == SA || is_letter(a) || a == NU) && (b == SA || is_letter(b) || b == NU)) return 0;
    return 1;
}

void lbk_init(lbk_iter *it, const char *s, size_t n, int keep_all) {
    *it = (lbk_iter){ .s = s, .n = (s != NULL) ? n : 0, .keep_all = keep_all, .cls = -1, .before = -1 };
}

size_t lbk_next(lbk_iter *it) {
    while (it->pos < it->n) {
        size_t len, at = it->pos;
        uint32_t cp = decode(it->s, it->n, at, &len);
        int c = class_of(cp);
        if (it->keep_all && (c == ID || c == SA || (c == NS && cp >= 0x3041))) c = AL;
        it->pos += len;
        if ((c == CM || c == ZWJ) && it->cls >= 0 && it->cls != ZW) {      /* LB9 */
            it->flags = (it->flags & ~F_ZWJ) | (c == ZWJ ? F_ZWJ : 0);
            continue;
        }
        int joins = (c == ZWJ) ? F_ZWJ : 0;
        if (c == CM || c == ZWJ) c = AL;                                   /* LB10 */
        int wide = is_wide(cp);
        int cut = it->cls >= 0 && breaks(it->before, it->cls, c, it->flags, cp);
        int f = joins | (wide ? F_WIDE : 0) | (is_lead_vowel(cp) ? F_LEAD : 0);
        if (c == RI && !(it->cls == RI && (it->flags & F_RI_ODD))) f |= F_RI_ODD;
        if (c == NU || ((it->flags & F_NUM) && (c == SY || c == IS || c == CL || c == CP))) f |= F_NUM;
        it->flags = f;
        it->before = it->cls;
        it->cls = c;
        if (cut) return at;
    }
    return it->n;
}

/* Start of the last k code points of s[0, n). */
static size_t tail_from(const char *s, size_t n, unsigned k) {
    while (n > 0 && k > 0) {
        --n;
        if (((unsigned char)s[n] & 0xC0) != 0x80) --k;
    }
    return n;
}

int lbk_between(const char *a, size_t na, const char *b, size_t nb, int keep_all) {
    enum { CTX = 4, CP_MAX = 4 };          /* code points of context on the left; bytes of one */
    char buf[CTX * CP_MAX + CP_MAX];
    if (a == NULL || b == NULL || na == 0 || nb == 0) return 0;
    size_t from = tail_from(a, na, CTX), la = na - from;
    if (la > CTX * CP_MAX) { from = na - CTX * CP_MAX; la = CTX * CP_MAX; }
    size_t lb;
    (void)decode(b, nb, 0, &lb);
    memcpy(buf, a + from, la);
    memcpy(buf + la, b, lb);
    return lbk_last(buf, la + lb, keep_all) == la;
}

size_t lbk_last(const char *s, size_t n, int keep_all) {
    lbk_iter it;
    size_t last = 0, p;
    lbk_init(&it, s, n, keep_all);
    while ((p = lbk_next(&it)) < it.n) last = p;
    return last;
}

int lbk_soft_hyphen(const char *s, size_t cut) {
    return s != NULL && cut >= 2 && (unsigned char)s[cut - 2] == 0xC2 && (unsigned char)s[cut - 1] == 0xAD;
}
