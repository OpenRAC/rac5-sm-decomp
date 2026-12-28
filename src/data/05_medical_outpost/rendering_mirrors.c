/* Rendering walks the layer objects and checks control bytes after the pointer. */
MirrorLayerSlot mirror_layer_slot[1] = {
#include "data_inc/D_L05_001F790C.inc"
};

/* Four points copied together before rendering the mirror. */
Vec4 mirror_quad_points[4] = {
#include "data_inc/D_L05_00211D20.inc"
};

/* Six width and height pairs copied before rendering. */
MirrorSize mirror_render_sizes[6] = {
#include "data_inc/D_L05_00211D60.inc"
};
