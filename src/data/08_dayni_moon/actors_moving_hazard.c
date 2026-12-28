/* Effect handle used when updating a falling marker. */
s32 falling_marker_emitter[1] = {
#include "data_inc/D_L08_00251BCC.inc"
};

/* Marker update copies this vector into both proximity queries. */
AlignedPoint falling_marker_query_vector[1] = {
#include "data_inc/D_L08_0026F640.inc"
};

/* Height spring uses stiffness damping and a speed limit. */
TurnSpring falling_marker_spring[1] = {
#include "data_inc/D_L08_0026F7E0.inc"
};

/* Marker update selects damage by difficulty slot. */
f32 falling_marker_damage[2] = {
#include "data_inc/D_L08_0026F7F0.inc"
};

/* First shared filter passed to nearby object queries. */
s32 dayni_query_filter_a[1] = {
#include "data_inc/D_L08_00278508.inc"
};

/* Second shared filter passed to nearby object queries. */
s32 dayni_query_filter_b[1] = {
#include "data_inc/D_L08_0027850C.inc"
};
