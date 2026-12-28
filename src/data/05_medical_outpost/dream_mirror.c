u32 D_L05_001F6684[1] = {0}; /* D_L05_001F6684 */

/* Right and up offsets begin the first of seven part placements. */
f32 dream_mirror_placements[2] = {
#include "data_inc/D_L05_001F6688.inc"
};

/* Update scales the right and up factors of seven consecutive placements. */
MirrorPlacementSuffix dream_mirror_scales_and_offsets[1] = {
#include "data_inc/D_L05_001F6690.inc"
};

/* Used with the first portal effect and its shape. */
u32 outpost_portal_first_handle[1] = {
#include "data_inc/D_L05_001F7824.inc"
};

/* Passed with the first portal effect handle. */
u32 outpost_portal_first_shape[10] = {
#include "data_inc/D_L05_001F7828.inc"
};

/* Teleporter writes the current colour into the opening word. */
PortalGlowBlock outpost_portal_first_glow_color[1] = {
#include "data_inc/D_L05_001F7850.inc"
};

/* Used with the second portal effect and its shape. */
u32 outpost_portal_second_handle[1] = {
#include "data_inc/D_L05_001F785C.inc"
};

/* Scale sets the tip offset along the right vector. */
PortalShape outpost_portal_second_shape[1] = {
#include "data_inc/D_L05_001F7860.inc"
};

/* Teleporter resets and updates the colour in the first word. */
PortalGlowBlock outpost_portal_second_glow_color[1] = {
#include "data_inc/D_L05_001F7888.inc"
};

/* Used with the third portal effect and its shape. */
u32 outpost_portal_third_handle[1] = {
#include "data_inc/D_L05_001F7894.inc"
};

/* Passed with the third portal effect handle. */
u32 outpost_portal_third_shape[13] = {
#include "data_inc/D_L05_001F7898.inc"
};

/* Mirror activation looks up the class and stores its entry in the following word. */
u32 mirror_class_key[1] = {
#include "data_inc/D_L05_001F7908.inc"
};

/* Rendering walks the layer objects and checks control bytes after the pointer. */
MirrorLayerSlot mirror_layer_slot[1] = {
#include "data_inc/D_L05_001F790C.inc"
};

u32 D_L05_001F7914[2] = {
#include "data_inc/D_L05_001F7914.inc"
};

/* First sound lookup result read through a global pointer. */
DataAddress quark_chainsaw_spawn_sound[1] = {0}; /* D_L05_001F7BB4 */

/* Second sound lookup result read through a global pointer. */
AddressBlock16 quark_chainsaw_cleanup_sound[1] = {
#include "data_inc/D_L05_001F7BB8.inc"
};

/* Flash settings include the bounds used to randomise the search delay. */
TargetDelayBlock quark_doctor_target_settings[1] = {
#include "data_inc/D_L05_001F7BC8.inc"
};

/* Begins with offsets and scale factors for a single mirror part. */
VectorWithResources dream_mirror_single_placement[1] = {
#include "data_inc/D_L05_0020E0E0.inc"
};

/* Four points copied together before rendering the mirror. */
Vec4 mirror_quad_points[4] = {
#include "data_inc/D_L05_00211D20.inc"
};

/* Six width and height pairs copied before rendering. */
MirrorSize mirror_render_sizes[6] = {
#include "data_inc/D_L05_00211D60.inc"
};

/* First input for the first default bounding shape. */
Vec4 mirror_first_shape_vector[1] = {
#include "data_inc/D_L05_00211D78.inc"
};

/* Second input shared by both default bounding shapes. */
Vec4 mirror_shared_shape_vector[1] = {0}; /* D_L05_00211D88 */

/* First input for the second default bounding shape. */
Vec4 mirror_second_shape_vector[1] = {
#include "data_inc/D_L05_00211D98.inc"
};

/* Contact damage uses the opening vector as a direction. */
VectorWithResources quark_chainsaw_direction[1] = {
#include "data_inc/D_L05_00212C10.inc"
};

/* Jump table of a switch in UpdateQuarkDoctor. */
u32 switch_update_quark_doctor[10] = {
#include "data_inc/D_L05_00212D10.inc"
};
