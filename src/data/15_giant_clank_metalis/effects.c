/* Used in both the burst and streak table setup. */
GiantEmitterInput giant_clank_emitter_inputs[3] = {
#include "data_inc/D_L15_0015BAAC.inc"
};

u32 giant_clank_effect_part_0_descriptor[54] = {
#include "data_inc/D_L15_0015D138.inc"
};

u32 giant_clank_effect_part_1_descriptor[54] = {
#include "data_inc/D_L15_0015D210.inc"
};

u32 giant_clank_effect_part_2[68] = {
#include "data_inc/D_L15_0015D2E8.inc"
};

/* Used to create the particle handle for timed emission. */
s32 giant_clank_particle_key[1] = {
#include "data_inc/D_L15_0015DF78.inc"
};

/* Starting seed also used to detect a repeated value. */
f32 giant_clank_effect_seed[1] = {
#include "data_inc/D_L15_0015DF80.inc"
};

/* Passed to the final particle handle setup. */
s32 giant_clank_extra_particle_key[1] = {
#include "data_inc/D_L15_0015DF84.inc"
};

/* Debris settings passed to each path piece during setup. */
GiantDebrisSettings giant_clank_path_debris_settings[1] = {
#include "data_inc/D_L15_0016F590.inc"
};

/* Allocation source name for the debris emitter array. */
char giant_clank_debris_alloc_file[24] = {
#include "data_inc/D_L15_0016F820.inc"
};

/* Lifetime speed cone and spin settings shared by the debris emitters. */
GiantDebrisSettings giant_clank_bomber_debris_settings[1] = {
#include "data_inc/D_L15_0016FA88.inc"
};

/* Debris kind selected by emitter index. */
s32 giant_clank_bomber_debris_kinds[4] = {
#include "data_inc/D_L15_0016FAB0.inc"
};

/* Debris kind selected by emitter index. */
s32 giant_clank_ship_debris_kinds[9] = {
#include "data_inc/D_L15_0016FC70.inc"
};

/* Lifetime speed cone and spin settings shared by the debris emitters. */
GiantDebrisSettings giant_clank_ship_debris_settings[1] = {
#include "data_inc/D_L15_0016FCC0.inc"
};

/* Passed with the position from the matrix. */
f32 giant_clank_ship_effect_parameters[6] = {
#include "data_inc/D_L15_0016FD38.inc"
};

u32 D_L15_0016FD50[1] = {
#include "data_inc/D_L15_0016FD50.inc"
};

GiantEffectLimits giant_clank_ship_effect_limits[1] = {
#include "data_inc/D_L15_0016FD54.inc"
};

u32 giant_clank_ship_effect_pair[2] = {
#include "data_inc/D_L15_0016FDC0.inc"
};

/* Jump table of a switch in UpdateEmitterGroups. */
u32 switch_update_emitter_groups[5] = {
#include "data_inc/D_L15_0016FEA0.inc"
};

/* Lifetime speed cone and spin settings shared by the debris emitters. */
GiantDebrisSettings giant_clank_flyer_debris_settings[1] = {
#include "data_inc/D_L15_0016FEC8.inc"
};

/* Debris kind selected by emitter index. */
s32 giant_clank_flyer_debris_kinds[8] = {
#include "data_inc/D_L15_0016FEF0.inc"
};

/* Debris kind selected by emitter index. */
s32 giant_clank_turret_debris_kinds[4] = {
#include "data_inc/D_L15_001700B8.inc"
};

/* Lifetime speed cone and spin settings shared by the debris emitters. */
GiantDebrisSettings giant_clank_turret_debris_settings[1] = {
#include "data_inc/D_L15_001700E0.inc"
};

/* Passed with the position from the matrix. */
f32 giant_clank_turret_effect_parameters[6] = {
#include "data_inc/D_L15_00170168.inc"
};

u32 D_L15_00170180[1] = {
#include "data_inc/D_L15_00170180.inc"
};

GiantEffectLimits giant_clank_turret_effect_limits[1] = {
#include "data_inc/D_L15_00170184.inc"
};

u32 giant_clank_turret_effect_pair[2] = {
#include "data_inc/D_L15_001701F0.inc"
};

/* The renderer packs palette indices with the values for each layer. */
PaletteRow giant_palette_rows[11] = {
#include "data_inc/D_L15_001704B4.inc"
};

/* The effect initializer packs the palette layers. The last word is unidentified. */
PaletteRowStorage giant_effect_palette[1] = {
#include "data_inc/D_L15_00170690.inc"
};

GiantEffectPart giant_clank_effect_parts[3] = {
#include "data_inc/D_L15_001706E0.inc"
};

u32 D_L15_00170734[1] = {0}; /* D_L15_00170734 */

PaletteRow giant_alternate_palette[7] = {
#include "data_inc/D_L15_00170738.inc"
};

u32 D_L15_00170834[1] = {0}; /* D_L15_00170834 */

/* Indexed color combined with particle alpha. */
u32 giant_clank_debris_colors[8] = {
#include "data_inc/D_L15_00170C08.inc"
};

/* Passed alongside the template. */
VectorSlot giant_clank_effect_frame_offset[1] = {
#include "data_inc/D_L15_00170D20.inc"
};

/* Local point used to compute the end of the debris curve. */
f32 giant_clank_debris_destination[4] = {
#include "data_inc/D_L15_00170D30.inc"
};

GiantLinkInfo giant_clank_effect_link[1] = {
#include "data_inc/D_L15_00170D40.inc"
};

/* Copied before replacing the particle color. */
GiantClankParticleData giant_clank_particle_template[1] = {
#include "data_inc/D_L15_00171448.inc"
};
