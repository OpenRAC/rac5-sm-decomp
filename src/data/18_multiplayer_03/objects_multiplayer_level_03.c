/* Initial center used when spawning pieces. */
MpLocalPoint cannon_piece_center[1] = {
#include "data_inc/D_L18_001D6270.inc"
};

/* Ring coordinates indexed by piece kind. */
MpTripleOffsets cannon_piece_rings[1] = {
#include "data_inc/D_L18_001D63D8.inc"
};

/* Creation identifiers indexed by the layout kind. */
s32 cannon_piece_kinds[4] = {
#include "data_inc/D_L18_001D6400.inc"
};

/* Kinds and headings selected by user with a view bit to hide. */
MpPieceLayout cannon_piece_layouts[4] = {
#include "data_inc/D_L18_001D6410.inc"
};

/* Passed to the particle initializer for newly spawned pieces. */
MpDebrisLaunch cannon_piece_launch[1] = {
#include "data_inc/D_L18_001D6480.inc"
};

/* Motion parameters stored on each new piece. */
MpDebrisMotion cannon_piece_motion[1] = {
#include "data_inc/D_L18_001D6498.inc"
};
