/* Texture handles indexed by icon code in text. */
u32 hud_icon_textures[46] = {0}; /* D_L01_001FB9D0 */

/* First font handle used when drawing text. */
s32 font_texture[1] = {0}; /* D_L01_001FBDD0 */

/* Last color saved during string drawing. */
u32 text_saved_color[1] = {0}; /* D_L01_001FBDF0 */

/* Starts the next string with the saved color. */
u8 text_use_saved_color[1] = {0}; /* D_L01_001FBDF4 */

/* Allows embedded codes to change the drawing color. */
u8 text_color_codes_enabled[1] = {
#include "data_inc/D_L01_001FBE10.inc"
};

/* Packed colors indexed by text control codes. */
u32 text_color_table[16] = {
#include "data_inc/D_L01_001FBF88.inc"
};

/* Address of the default color temporarily changed for blinking text. */
u32 text_color_address[1] = {
#include "data_inc/D_L01_001FBFCC.inc"
};

/* Vertical offset added before drawing formatted text */
u16 D_L01_001FCA88[2] = {
#include "data_inc/D_L01_001FCA88.inc"
};

/* Vertical adjustment added to the top of a glyph. */
f32 pal_glyph_y_offset[1] = {0}; /* D_PAL_L01_001F7D28 */

/* Vertical adjustment selected for the smallest text scale range. */
f32 pal_glyph_small_offset[1] = {
#include "data_inc/D_PAL_L01_001F7D2C.inc"
};

/* Vertical adjustment selected for the intermediate reduced text scale range. */
f32 pal_glyph_medium_offset[1] = {
#include "data_inc/D_PAL_L01_001F7D30.inc"
};
