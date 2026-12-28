/* Enables drawing of flat layers. */
u8 g_DRAW_Do2D[1] = {
#include "data_inc/D_01EF0D81.inc"
};

/* The leading flag enables drawing of spatial layers. */
u8 g_DRAW_Do3D[10] = {
#include "data_inc/D_01EF0D82.inc"
};

/* The draw loop sends this tag for unfogged textured drawing. */
GifPacket scissor_giftag_textured_unfogged[1] = {
#include "data_inc/D_01EF5740.inc"
};
