/* Texture handle used for Hangul glyph cells. */
s32 hangul_texture[1] = {0}; /* D_L01_001FBDD4 */

/* Glyph code indexed by initial consonant. */
u8 hangul_lead_glyph[24] = {
#include "data_inc/D_L01_001FBE18.inc"
};

/* Glyph code indexed by vowel. */
u8 hangul_vowel_glyph[24] = {
#include "data_inc/D_L01_001FBE30.inc"
};

/* Glyph code indexed by final consonant. */
u8 hangul_tail_glyph[32] = {
#include "data_inc/D_L01_001FBE48.inc"
};

/* Layout choices by vowel and number of glyphs. */
HangulVowelLayout hangul_vowel_layouts[21] = {
#include "data_inc/D_L01_001FBE68.inc"
};

/* Texture cell for the first glyph of a syllable. */
u8 hangul_first_cell[32] = {
#include "data_inc/D_L01_001FBF10.inc"
};

/* Texture cell for the second glyph of a syllable. */
u8 hangul_second_cell[56] = {
#include "data_inc/D_L01_001FBF30.inc"
};

/* Texture cell for the third glyph of a syllable. */
u8 hangul_third_cell[32] = {
#include "data_inc/D_L01_001FBF68.inc"
};
