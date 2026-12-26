/*
 * libFuzzer harness for html_parse (Hito 2).
 *
 * Goal: arbitrary bytes through the full parse + query + free pipeline must
 * never crash, leak, or trigger UB.
 *
 * Build & run: make fuzz   (clang + -fsanitize=fuzzer,address,undefined)
 */

#include "lexbor_quarantine.h"
#include "html_parse.h"
#include "css_import.h"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    hp_config cfg = hp_config_default();
    cfg.strip_scripts = 0; /* keep scripts so the per-script extractor is exercised */
    hp_document *doc = NULL;

    if (hp_parse((const char *)data, size, &cfg, &doc) == HP_OK) {
        size_t len = 0;
        char *text = hp_extract_text(doc, &len);
        hp_free(text);

        char *title = hp_get_title(doc, &len);
        hp_free(title);

        /* Per-script extraction over hostile markup: each script its own buffer,
         * bounded by HP_MAX_SCRIPTS, freed as a unit. Must never crash/leak/UB.
         * Invariant (Hito 24 EXT): every entry is EITHER inline (text set, src
         * NULL) or external (src set, text NULL) -- never both, never neither. */
        size_t nscripts = 0;
        hp_script *scripts = hp_extract_script_list(doc, &nscripts);
        if (nscripts > HP_MAX_SCRIPTS) __builtin_trap();
        for (size_t i = 0; i < nscripts; i++) {
            if ((scripts[i].text != NULL) == (scripts[i].src != NULL)) __builtin_trap();
            if (scripts[i].text == NULL && scripts[i].len != 0) __builtin_trap();
        }
        hp_free_scripts(scripts, nscripts);

        /* Stylesheet-href extraction over hostile markup (Hito 27): bounded by
         * HP_MAX_STYLESHEETS, every entry a non-empty owned string. */
        size_t nsheets = 0;
        hp_stylesheet *hrefs = hp_extract_stylesheets(doc, &nsheets);
        if (nsheets > HP_MAX_STYLESHEETS) __builtin_trap();
        if ((hrefs == NULL) != (nsheets == 0)) __builtin_trap();
        for (size_t i = 0; i < nsheets; i++) {
            if (hrefs[i].href == NULL || hrefs[i].href[0] == '\0') __builtin_trap();
            if (hrefs[i].media != NULL && hrefs[i].media[0] == '\0') __builtin_trap();
            char mo[CI_COND_MAX];
            if (hrefs[i].media != NULL &&
                ci_link_media(hrefs[i].media, strlen(hrefs[i].media), mo, sizeof mo) == CI_LM_WRAP) {
                for (const char *q = mo; *q; ++q)
                    if (*q == '{' || *q == '}' || *q == ';' || *q == '\\') __builtin_trap();
            }
        }
        hp_free_stylesheets(hrefs, nsheets);

        (void)hp_element_count(doc);
        (void)hp_script_count(doc);
        (void)hp_event_handler_count(doc);
    }
    hp_document_free(doc);
    return 0;
}
