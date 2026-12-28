/* Flat shaded rectangles use this flag when building their drawing tag. */
u8 g_SYSTEM_BlendEnabled[1] = {
#include "data_inc/D_01EF5701.inc"
};

/* The quad builder copies the leading tag before writing texture coordinates. */
QuadTagData textured_quad_tag[1] = {
#include "data_inc/D_01EF5800.inc"
};

/* The line renderer tests this flag for fully opaque colors. */
u8 g_bTryAntialias[1] = {
#include "data_inc/D_01EF5CA0.inc"
};
