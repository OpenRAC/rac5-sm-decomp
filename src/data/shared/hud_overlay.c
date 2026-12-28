/* Flag tested when drawing the travel overlay */
u8 D_L01_001FC158[1] = {0}; /* D_L01_001FC158 */

/* Numerator of the travel gauge fill percentage */
f32 travel_gauge_value[1] = {0}; /* D_L01_001FC15C */

/* Split into whole and fractional parts for display */
f32 travel_display_value[1] = {0}; /* D_L01_001FC160 */

/* Selects a name and color for the travel overlay */
u32 travel_label_index[1] = {0}; /* D_L01_001FC164 */

/* Divisor for the travel gauge fill percentage */
f32 travel_gauge_maximum[1] = {
#include "data_inc/D_L01_001FC168.inc"
};

/* Position passed to the overlay marker draw */
Vec3 travel_marker_position[1] = {0}; /* D_L01_001FC170 */

/* Image handle checked before querying its dimensions */
u32 travel_overlay_image[1] = {
#include "data_inc/D_L01_001FC180.inc"
};

/* Formats the fractional part in hundredths. */
char travel_fraction_format[5] = {
#include "data_inc/D_L01_002115B8.inc"
};

/* Drawn between the two parts of the overlay number. */
char travel_decimal_separator[2] = {
#include "data_inc/D_L01_002115C0.inc"
};

/* Formats the whole part of the overlay number. */
char travel_integer_format[3] = {
#include "data_inc/D_L01_002115C8.inc"
};

/* Selects the localized travel label. */
s32 travel_label_ids[4] = {
#include "data_inc/D_L01_002115E0.inc"
};

/* Travel label colors before the overlay alpha is applied. */
u32 travel_label_colors[4] = {
#include "data_inc/D_L01_002115F0.inc"
};

/* Color table passed to the travel marker drawing routine. */
u32 travel_marker_colors[4] = {
#include "data_inc/D_L01_00211600.inc"
};
