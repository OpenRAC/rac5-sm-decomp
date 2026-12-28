/* Icon numbers indexed by menu row and column. */
LanguageGridRow pal_language_icons[4] = {
#include "data_inc/D_PAL_FE_00031350.inc"
};

/* Language identifiers indexed by menu row and column. */
LanguageGridRow pal_language_ids[4] = {
#include "data_inc/D_PAL_FE_00031390.inc"
};

/* Horizontal cursor position in the language menu. */
s32 pal_language_column[1] = {0}; /* D_PAL_FE_000313F8 */

/* Vertical cursor position in the language menu. */
s32 pal_language_row[1] = {0}; /* D_PAL_FE_000313FC */

/* First word counts down after cursor movement before applying a language change. */
s32 pal_language_delay[3] = {
#include "data_inc/D_PAL_FE_00031400.inc"
};

/* Text identifier indexed by language. */
s32 pal_language_labels[13] = {
#include "data_inc/D_PAL_FE_00033848.inc"
};
