char D_L15_00143E00[8] = {
#include "data_inc/D_L15_00143E00.inc"
};

u32 D_L15_00143EA8[2] = {0}; /* D_L15_00143EA8 */

u32 D_L15_0015070C[61] = {0}; /* D_L15_0015070C */

/* Toggles when the countdown expires. */
u8 giant_clank_toggle[1] = {0}; /* D_L15_001516A4 */

u8 D_L15_001516A7[1] = {0}; /* D_L15_001516A7 */

/* Receives the second float passed to the toggle setup. */
f32 D_L15_001516A8[1] = {
#include "data_inc/D_L15_001516A8.inc"
};

/* Receives the first float passed to the toggle setup. */
f32 D_L15_001516AC[1] = {
#include "data_inc/D_L15_001516AC.inc"
};

u32 D_L15_0015BBE4[81] = {
#include "data_inc/D_L15_0015BBE4.inc"
};

/* Leading bytes of the first trail record initialized during bomber setup. */
u8 giant_clank_bomber_trail_first[2] = {
#include "data_inc/D_L15_0015BEA0.inc"
};

u16 D_L15_0015BEA2[207] = {
#include "data_inc/D_L15_0015BEA2.inc"
};

/* Leading bytes of the second trail record initialized during bomber setup. */
u8 giant_clank_bomber_trail_second[2] = {
#include "data_inc/D_L15_0015C040.inc"
};

u16 D_L15_0015C042[207] = {
#include "data_inc/D_L15_0015C042.inc"
};

/* Leading bytes of the third trail record initialized during bomber setup. */
u8 giant_clank_bomber_trail_third[2] = {
#include "data_inc/D_L15_0015C1E0.inc"
};

u16 D_L15_0015C1E2[207] = {
#include "data_inc/D_L15_0015C1E2.inc"
};

/* Leading bytes of the first trail record initialized during ship setup. */
u8 giant_clank_ship_trail_first[2] = {
#include "data_inc/D_L15_0015C3A0.inc"
};

u16 D_L15_0015C3A2[207] = {
#include "data_inc/D_L15_0015C3A2.inc"
};

/* Leading bytes of the second ship trail record. */
u8 giant_clank_ship_trail_second[2] = {
#include "data_inc/D_L15_0015C540.inc"
};

u16 D_L15_0015C542[207] = {
#include "data_inc/D_L15_0015C542.inc"
};

u32 D_L15_0015C6EC[3] = {
#include "data_inc/D_L15_0015C6EC.inc"
};

/* Flyer setup initializes subobjects and stores a reciprocal here. */
u32 giant_clank_flyer_setup[68] = {
#include "data_inc/D_L15_0015C6F8.inc"
};

u32 D_L15_0015C9A8[16] = {
#include "data_inc/D_L15_0015C9A8.inc"
};

/* Shared by the initialization and attachment calls. */
u32 D_L15_0015C9E8[7] = {
#include "data_inc/D_L15_0015C9E8.inc"
};

u32 D_L15_0015CA04[1] = {
#include "data_inc/D_L15_0015CA04.inc"
};

u32 D_L15_0015CA08[66] = {
#include "data_inc/D_L15_0015CA08.inc"
};

/* Shot setup initializes subobjects in the first group. */
u32 giant_clank_first_shot_group[88] = {
#include "data_inc/D_L15_0015CCD0.inc"
};

/* Shot setup initializes subobjects in the second group. */
u32 giant_clank_second_shot_group[88] = {
#include "data_inc/D_L15_0015CE30.inc"
};

u32 D_L15_0015D138[54] = {
#include "data_inc/D_L15_0015D138.inc"
};

u32 D_L15_0015D210[54] = {
#include "data_inc/D_L15_0015D210.inc"
};

u32 D_L15_0015D2E8[68] = {
#include "data_inc/D_L15_0015D2E8.inc"
};

/* Local points transformed at the stride of the curved burst records. */
u32 giant_clank_burst_points[94] = {
#include "data_inc/D_L15_0015D400.inc"
};

/* Table with an index and handle in each entry. */
GiantClankKeyData giant_clank_registered_entries[1] = {
#include "data_inc/D_L15_0015D578.inc"
};

u32 D_L15_0015D64C[495] = {
#include "data_inc/D_L15_0015D64C.inc"
};

u16 D_L15_0015DE0A[31] = {
#include "data_inc/D_L15_0015DE0A.inc"
};

u32 D_L15_0015DE48[8] = {
#include "data_inc/D_L15_0015DE48.inc"
};

/* Address passed as the unused first argument to the first shot setup. */
u32 D_L15_0015DE68[1] = {
#include "data_inc/D_L15_0015DE68.inc"
};

u32 D_L15_0015DE6C[3] = {
#include "data_inc/D_L15_0015DE6C.inc"
};

u32 D_L15_0015DE78[8] = {
#include "data_inc/D_L15_0015DE78.inc"
};

/* Address passed as the unused first argument to the second shot setup. */
u32 D_L15_0015DE98[1] = {
#include "data_inc/D_L15_0015DE98.inc"
};

u32 D_L15_0015DE9C[3] = {
#include "data_inc/D_L15_0015DE9C.inc"
};

u32 D_L15_0015DEA8[8] = {
#include "data_inc/D_L15_0015DEA8.inc"
};

/* Address passed as the unused first argument to turret setup. */
u32 D_L15_0015DEC8[1] = {
#include "data_inc/D_L15_0015DEC8.inc"
};

u32 D_L15_0015DECC[3] = {
#include "data_inc/D_L15_0015DECC.inc"
};

u32 D_L15_0015DED8[8] = {
#include "data_inc/D_L15_0015DED8.inc"
};

/* Address passed as the unused first argument to ship setup. */
u32 D_L15_0015DEF8[1] = {
#include "data_inc/D_L15_0015DEF8.inc"
};

u32 D_L15_0015DEFC[3] = {
#include "data_inc/D_L15_0015DEFC.inc"
};

u32 D_L15_0015DF08[8] = {
#include "data_inc/D_L15_0015DF08.inc"
};

/* Address passed as the unused first argument to bomber setup. */
u32 D_L15_0015DF28[1] = {
#include "data_inc/D_L15_0015DF28.inc"
};

u32 D_L15_0015DF2C[3] = {
#include "data_inc/D_L15_0015DF2C.inc"
};

u32 D_L15_0015DF38[8] = {
#include "data_inc/D_L15_0015DF38.inc"
};

/* Address passed as the unused first argument to flyer setup. */
u32 D_L15_0015DF58[1] = {
#include "data_inc/D_L15_0015DF58.inc"
};

u32 D_L15_0015DF5C[5] = {
#include "data_inc/D_L15_0015DF5C.inc"
};

/* Used to create the particle handle for timed emission. */
s32 giant_clank_particle_key[1] = {
#include "data_inc/D_L15_0015DF78.inc"
};

/* Bounds the random seed loop. */
u32 giant_clank_seed_iterations[1] = {0}; /* D_L15_0015DF7C */

/* Starting seed also used to detect a repeated value. */
f32 giant_clank_effect_seed[1] = {
#include "data_inc/D_L15_0015DF80.inc"
};

/* Passed to the final particle handle setup. */
s32 giant_clank_extra_particle_key[1] = {
#include "data_inc/D_L15_0015DF84.inc"
};

u32 D_L15_0015E324[1] = {0}; /* D_L15_0015E324 */

u8 D_L15_0016EFAD[2] = {
#include "data_inc/D_L15_0016EFAD.inc"
};

u8 D_L15_0016EFAF[1] = {0}; /* D_L15_0016EFAF */

u32 D_L15_0016EFB4[1] = {
#include "data_inc/D_L15_0016EFB4.inc"
};

u32 D_L15_0016EFB8[1] = {
#include "data_inc/D_L15_0016EFB8.inc"
};

u32 D_L15_0016EFBC[1] = {
#include "data_inc/D_L15_0016EFBC.inc"
};

u32 D_L15_0016EFC0[1] = {
#include "data_inc/D_L15_0016EFC0.inc"
};

u32 D_L15_0016EFC4[1] = {
#include "data_inc/D_L15_0016EFC4.inc"
};

u32 D_L15_0016EFC8[1] = {
#include "data_inc/D_L15_0016EFC8.inc"
};

u32 D_L15_0016EFCC[1] = {
#include "data_inc/D_L15_0016EFCC.inc"
};

u32 D_L15_0016EFD0[1] = {
#include "data_inc/D_L15_0016EFD0.inc"
};

u32 D_L15_0016EFD4[1] = {
#include "data_inc/D_L15_0016EFD4.inc"
};

u32 D_L15_0016EFD8[1] = {
#include "data_inc/D_L15_0016EFD8.inc"
};

u32 D_L15_0016EFDC[1] = {
#include "data_inc/D_L15_0016EFDC.inc"
};

u32 D_L15_0016EFE0[1] = {
#include "data_inc/D_L15_0016EFE0.inc"
};

u32 D_L15_0016EFE4[1] = {
#include "data_inc/D_L15_0016EFE4.inc"
};

u32 D_L15_0016EFE8[1] = {
#include "data_inc/D_L15_0016EFE8.inc"
};

u32 D_L15_0016EFEC[1] = {
#include "data_inc/D_L15_0016EFEC.inc"
};

u32 D_L15_0016EFF0[1] = {
#include "data_inc/D_L15_0016EFF0.inc"
};

u32 D_L15_0016EFF4[1] = {
#include "data_inc/D_L15_0016EFF4.inc"
};

u32 D_L15_0016EFF8[1] = {
#include "data_inc/D_L15_0016EFF8.inc"
};

u32 D_L15_0016EFFC[1] = {
#include "data_inc/D_L15_0016EFFC.inc"
};

char D_L15_0016F0F8[4] = {
#include "data_inc/D_L15_0016F0F8.inc"
};

u32 D_L15_0016F0FC[1] = {0}; /* D_L15_0016F0FC */

u32 D_L15_0016F100[1] = {
#include "data_inc/D_L15_0016F100.inc"
};

u32 D_L15_0016F104[4] = {
#include "data_inc/D_L15_0016F104.inc"
};

u32 D_L15_0016F114[1] = {
#include "data_inc/D_L15_0016F114.inc"
};

u32 D_L15_0016F118[20] = {
#include "data_inc/D_L15_0016F118.inc"
};

u8 D_L15_0016F16B[5] = {0}; /* D_L15_0016F16B */

u16 D_L15_0016F182[3] = {0}; /* D_L15_0016F182 */

u32 D_L15_0016F1A4[3] = {0}; /* D_L15_0016F1A4 */

u32 D_L15_0016F1B0[5] = {
#include "data_inc/D_L15_0016F1B0.inc"
};

u32 D_L15_0016F1C4[1] = {0}; /* D_L15_0016F1C4 */

u8 D_L15_0016F1DD[19] = {
#include "data_inc/D_L15_0016F1DD.inc"
};

char D_L15_0016F1F0[41] = {
#include "data_inc/D_L15_0016F1F0.inc"
};

u8 D_L15_0016F219[7] = {0}; /* D_L15_0016F219 */

/* Selected index supplies the current record. */
u32 giant_clank_selection_records[22] = {
#include "data_inc/D_L15_0016F230.inc"
};

/* Component multipliers selected by level. */
Vec4 giant_clank_level_factors[3] = {
#include "data_inc/D_L15_0016F308.inc"
};

u32 D_L15_0016F344[1] = {0}; /* D_L15_0016F344 */

u32 D_L15_0016F354[1] = {0}; /* D_L15_0016F354 */

u32 D_L15_0016F364[1] = {0}; /* D_L15_0016F364 */

/* Maps an input index to a unit vector. */
s32 giant_clank_unit_vector_indices[54] = {
#include "data_inc/D_L15_0016F3A8.inc"
};

/* Object type selects a handler record. */
u32 giant_clank_object_handlers[60] = {
#include "data_inc/D_L15_0016F480.inc"
};

/* Address stored in the link as its list head is initialized. */
u32 D_L15_0016F5B8[10] = {
#include "data_inc/D_L15_0016F5B8.inc"
};

/* Sweep callbacks selected when the mesh is absent. */
ShipSweepCallbacks giant_clank_no_mesh_callbacks[1] = {
#include "data_inc/D_L15_0016F5E0.inc"
};

/* Sweep callbacks selected when the mesh is present. */
ShipMeshCallbacks giant_clank_mesh_callbacks[1] = {
#include "data_inc/D_L15_0016F608.inc"
};

/* Address stored in the link as its list head is initialized. */
u32 D_L15_0016F720[10] = {
#include "data_inc/D_L15_0016F720.inc"
};

u32 D_L15_0016F7F0[12] = {
#include "data_inc/D_L15_0016F7F0.inc"
};

/* Allocation source name for the debris emitter array. */
char giant_clank_debris_alloc_file[24] = {
#include "data_inc/D_L15_0016F820.inc"
};

u32 D_L15_0016F940[10] = {
#include "data_inc/D_L15_0016F940.inc"
};

/* Local point transformed by the object matrix. */
LevelPoint D_L15_0016FA78[1] = {
#include "data_inc/D_L15_0016FA78.inc"
};

/* Lifetime speed cone and spin settings shared by the debris emitters. */
GiantDebrisSettings giant_clank_bomber_debris_settings[1] = {
#include "data_inc/D_L15_0016FA88.inc"
};

/* Debris kind selected by emitter index. */
s32 giant_clank_bomber_debris_kinds[4] = {
#include "data_inc/D_L15_0016FAB0.inc"
};

u32 D_L15_0016FAFC[1] = {0}; /* D_L15_0016FAFC */

u32 D_L15_0016FB04[1] = {
#include "data_inc/D_L15_0016FB04.inc"
};

/* Address stored when initializing the bomber list head. */
u32 giant_clank_bomber_link_data[10] = {
#include "data_inc/D_L15_0016FB38.inc"
};

u32 D_L15_0016FB60[58] = {
#include "data_inc/D_L15_0016FB60.inc"
};

/* Fixed stride input to the transform routine. */
u32 D_L15_0016FC48[4] = {
#include "data_inc/D_L15_0016FC48.inc"
};

u32 D_L15_0016FC64[1] = {0}; /* D_L15_0016FC64 */

/* Debris kind selected by emitter index. */
s32 giant_clank_ship_debris_kinds[9] = {
#include "data_inc/D_L15_0016FC70.inc"
};

u32 D_L15_0016FC94[1] = {0}; /* D_L15_0016FC94 */

u32 D_L15_0016FCBC[1] = {0}; /* D_L15_0016FCBC */

/* Lifetime speed cone and spin settings shared by the debris emitters. */
GiantDebrisSettings giant_clank_ship_debris_settings[1] = {
#include "data_inc/D_L15_0016FCC0.inc"
};

u32 D_L15_0016FD34[1] = {0}; /* D_L15_0016FD34 */

/* Passed with the position from the matrix. */
f32 D_L15_0016FD38[6] = {
#include "data_inc/D_L15_0016FD38.inc"
};

u32 D_L15_0016FD50[1] = {
#include "data_inc/D_L15_0016FD50.inc"
};

u32 D_L15_0016FD54[5] = {
#include "data_inc/D_L15_0016FD54.inc"
};

u32 D_L15_0016FD6C[1] = {
#include "data_inc/D_L15_0016FD6C.inc"
};

/* Address stored when initializing the ship list head. */
u32 giant_clank_ship_link_data[10] = {
#include "data_inc/D_L15_0016FD98.inc"
};

u32 D_L15_0016FDC0[2] = {
#include "data_inc/D_L15_0016FDC0.inc"
};

u32 D_L15_0016FDC8[54] = {
#include "data_inc/D_L15_0016FDC8.inc"
};

u32 D_L15_0016FEA0[5] = {
#include "data_inc/D_L15_0016FEA0.inc"
};

u32 D_L15_0016FEB4[1] = {0}; /* D_L15_0016FEB4 */

/* Local anchor transformed by the object matrix. */
f32 D_L15_0016FEB8[4] = {
#include "data_inc/D_L15_0016FEB8.inc"
};

/* Lifetime speed cone and spin settings shared by the debris emitters. */
GiantDebrisSettings giant_clank_flyer_debris_settings[1] = {
#include "data_inc/D_L15_0016FEC8.inc"
};

/* Debris kind selected by emitter index. */
s32 giant_clank_flyer_debris_kinds[8] = {
#include "data_inc/D_L15_0016FEF0.inc"
};

/* Address stored when initializing the flyer list head. */
u32 giant_clank_flyer_link_data[10] = {
#include "data_inc/D_L15_0016FF88.inc"
};

u32 D_L15_0016FFB0[58] = {
#include "data_inc/D_L15_0016FFB0.inc"
};

/* Fixed stride input to the transform routine. */
u32 D_L15_00170098[4] = {
#include "data_inc/D_L15_00170098.inc"
};

u32 D_L15_001700B4[1] = {0}; /* D_L15_001700B4 */

/* Debris kind selected by emitter index. */
s32 giant_clank_turret_debris_kinds[4] = {
#include "data_inc/D_L15_001700B8.inc"
};

/* Lifetime speed cone and spin settings shared by the debris emitters. */
GiantDebrisSettings giant_clank_turret_debris_settings[1] = {
#include "data_inc/D_L15_001700E0.inc"
};

/* Passed with the position from the matrix. */
u32 D_L15_00170168[6] = {
#include "data_inc/D_L15_00170168.inc"
};

u32 D_L15_00170180[1] = {
#include "data_inc/D_L15_00170180.inc"
};

u32 D_L15_00170184[5] = {
#include "data_inc/D_L15_00170184.inc"
};

u32 D_L15_0017019C[1] = {
#include "data_inc/D_L15_0017019C.inc"
};

/* Address stored when initializing the turret list head. */
u32 giant_clank_turret_link_data[10] = {
#include "data_inc/D_L15_001701C8.inc"
};

u32 D_L15_001701F0[2] = {
#include "data_inc/D_L15_001701F0.inc"
};

u32 D_L15_001701F8[58] = {
#include "data_inc/D_L15_001701F8.inc"
};

/* Lifetime speed cone and spin settings shared by the debris emitters. */
GiantDebrisSettings giant_clank_homing_shot_debris_settings[1] = {
#include "data_inc/D_L15_001702F0.inc"
};

u32 D_L15_0017032C[1] = {
#include "data_inc/D_L15_0017032C.inc"
};

u32 D_L15_00170338[10] = {
#include "data_inc/D_L15_00170338.inc"
};

u32 D_L15_00170360[10] = {
#include "data_inc/D_L15_00170360.inc"
};

u32 D_L15_00170388[66] = {
#include "data_inc/D_L15_00170388.inc"
};

u32 D_L15_00170494[8] = {
#include "data_inc/D_L15_00170494.inc"
};

u32 D_L15_001704B4[1] = {
#include "data_inc/D_L15_001704B4.inc"
};

u32 D_L15_001704B8[8] = {
#include "data_inc/D_L15_001704B8.inc"
};

u32 D_L15_001704D8[1] = {
#include "data_inc/D_L15_001704D8.inc"
};

u32 D_L15_001704DC[8] = {
#include "data_inc/D_L15_001704DC.inc"
};

u32 D_L15_001704FC[1] = {
#include "data_inc/D_L15_001704FC.inc"
};

u32 D_L15_00170500[8] = {
#include "data_inc/D_L15_00170500.inc"
};

u32 D_L15_00170520[1] = {
#include "data_inc/D_L15_00170520.inc"
};

u32 D_L15_00170524[8] = {
#include "data_inc/D_L15_00170524.inc"
};

u32 D_L15_00170544[1] = {
#include "data_inc/D_L15_00170544.inc"
};

u32 D_L15_00170548[8] = {
#include "data_inc/D_L15_00170548.inc"
};

u32 D_L15_00170568[1] = {
#include "data_inc/D_L15_00170568.inc"
};

u32 D_L15_0017056C[8] = {
#include "data_inc/D_L15_0017056C.inc"
};

u32 D_L15_0017058C[1] = {
#include "data_inc/D_L15_0017058C.inc"
};

u32 D_L15_00170590[8] = {
#include "data_inc/D_L15_00170590.inc"
};

u32 D_L15_001705B0[1] = {
#include "data_inc/D_L15_001705B0.inc"
};

u32 D_L15_001705B4[8] = {
#include "data_inc/D_L15_001705B4.inc"
};

u32 D_L15_001705D4[1] = {
#include "data_inc/D_L15_001705D4.inc"
};

u32 D_L15_001705D8[8] = {
#include "data_inc/D_L15_001705D8.inc"
};

u32 D_L15_001705F8[1] = {
#include "data_inc/D_L15_001705F8.inc"
};

u32 D_L15_001705FC[8] = {
#include "data_inc/D_L15_001705FC.inc"
};

u32 D_L15_0017061C[1] = {
#include "data_inc/D_L15_0017061C.inc"
};

u32 D_L15_00170620[8] = {
#include "data_inc/D_L15_00170620.inc"
};

/* First word of the palette record passed to the handle initializer. */
s32 D_L15_00170690[1] = {
#include "data_inc/D_L15_00170690.inc"
};

u32 D_L15_00170694[9] = {
#include "data_inc/D_L15_00170694.inc"
};

/* Address stored in the link as its list head is initialized. */
u32 D_L15_001706B8[10] = {
#include "data_inc/D_L15_001706B8.inc"
};

u32 D_L15_001706E4[6] = {
#include "data_inc/D_L15_001706E4.inc"
};

u32 D_L15_001706FC[1] = {
#include "data_inc/D_L15_001706FC.inc"
};

u32 D_L15_00170700[6] = {
#include "data_inc/D_L15_00170700.inc"
};

u32 D_L15_00170718[1] = {
#include "data_inc/D_L15_00170718.inc"
};

u32 D_L15_0017071C[7] = {
#include "data_inc/D_L15_0017071C.inc"
};

/* First word of the palette record passed to the alternate initializer. */
s32 D_L15_00170738[1] = {
#include "data_inc/D_L15_00170738.inc"
};

u32 D_L15_0017073C[8] = {
#include "data_inc/D_L15_0017073C.inc"
};

u32 D_L15_0017075C[1] = {
#include "data_inc/D_L15_0017075C.inc"
};

u32 D_L15_00170760[8] = {
#include "data_inc/D_L15_00170760.inc"
};

u32 D_L15_00170780[1] = {
#include "data_inc/D_L15_00170780.inc"
};

u32 D_L15_00170784[8] = {
#include "data_inc/D_L15_00170784.inc"
};

u32 D_L15_001707A4[1] = {
#include "data_inc/D_L15_001707A4.inc"
};

u32 D_L15_001707A8[8] = {
#include "data_inc/D_L15_001707A8.inc"
};

u32 D_L15_001707C8[1] = {
#include "data_inc/D_L15_001707C8.inc"
};

u32 D_L15_001707CC[8] = {
#include "data_inc/D_L15_001707CC.inc"
};

u32 D_L15_001707EC[1] = {
#include "data_inc/D_L15_001707EC.inc"
};

u32 D_L15_001707F0[8] = {
#include "data_inc/D_L15_001707F0.inc"
};

u32 D_L15_00170810[1] = {
#include "data_inc/D_L15_00170810.inc"
};

u32 D_L15_00170814[9] = {
#include "data_inc/D_L15_00170814.inc"
};

/* Address stored in the link as its list head is initialized. */
u32 D_L15_001709C8[40] = {
#include "data_inc/D_L15_001709C8.inc"
};

/* Allocation source name for aligned records. */
char D_L15_00170A68[24] = {
#include "data_inc/D_L15_00170A68.inc"
};

u32 D_L15_00170A80[5] = {
#include "data_inc/D_L15_00170A80.inc"
};

u32 D_L15_00170A94[33] = {
#include "data_inc/D_L15_00170A94.inc"
};

/* Address stored in the link as its list head is initialized. */
u32 D_L15_00170B18[10] = {
#include "data_inc/D_L15_00170B18.inc"
};

/* Address stored in the link as its list head is initialized. */
u32 D_L15_00170B68[40] = {
#include "data_inc/D_L15_00170B68.inc"
};

/* Passed alongside the template. */
u32 D_L15_00170D20[4] = {
#include "data_inc/D_L15_00170D20.inc"
};

/* Address stored in the link as its list head is initialized. */
u32 D_L15_00170D40[40] = {
#include "data_inc/D_L15_00170D40.inc"
};

/* Allocation source name for the aligned buffer. */
char D_L15_00170DE0[25] = {
#include "data_inc/D_L15_00170DE0.inc"
};

u8 D_L15_00170DF9[127] = {
#include "data_inc/D_L15_00170DF9.inc"
};

u32 D_L15_00170FEC[1] = {
#include "data_inc/D_L15_00170FEC.inc"
};

u32 D_L15_00170FF0[8] = {
#include "data_inc/D_L15_00170FF0.inc"
};

u32 D_L15_00171010[1] = {
#include "data_inc/D_L15_00171010.inc"
};

u32 D_L15_00171014[1] = {
#include "data_inc/D_L15_00171014.inc"
};

u32 D_L15_00171018[27] = {
#include "data_inc/D_L15_00171018.inc"
};

/* Launch preset copied into state before allocation. */
GiantLaunchPreset giant_clank_maxi_grid_preset[1] = {
#include "data_inc/D_L15_00171084.inc"
};

/* Launch preset copied into state before allocation. */
GiantLaunchPreset giant_clank_corvette_grid_preset[1] = {
#include "data_inc/D_L15_00171120.inc"
};

/* Launch preset copied into state before allocation. */
GiantLaunchPreset giant_clank_bomber_grid_preset[1] = {
#include "data_inc/D_L15_001711BC.inc"
};

/* Launch preset copied into state before allocation. */
GiantLaunchPreset giant_clank_lancer_grid_preset[1] = {
#include "data_inc/D_L15_00171258.inc"
};

u32 D_L15_001712F4[1] = {0}; /* D_L15_001712F4 */

u32 D_L15_001712F8[1] = {
#include "data_inc/D_L15_001712F8.inc"
};

u32 D_L15_001712FC[8] = {
#include "data_inc/D_L15_001712FC.inc"
};

u32 D_L15_0017131C[1] = {
#include "data_inc/D_L15_0017131C.inc"
};

u32 D_L15_00171320[1] = {
#include "data_inc/D_L15_00171320.inc"
};

u32 D_L15_00171324[27] = {
#include "data_inc/D_L15_00171324.inc"
};

u32 D_L15_00171390[2] = {
#include "data_inc/D_L15_00171390.inc"
};

u32 D_L15_00171398[2] = {
#include "data_inc/D_L15_00171398.inc"
};

u32 D_L15_001713A0[2] = {
#include "data_inc/D_L15_001713A0.inc"
};

u32 D_L15_001713A8[2] = {
#include "data_inc/D_L15_001713A8.inc"
};

u32 D_L15_001713B0[2] = {
#include "data_inc/D_L15_001713B0.inc"
};

u32 D_L15_001713B8[36] = {
#include "data_inc/D_L15_001713B8.inc"
};

/* Copied before replacing the particle color. */
GiantClankParticleData giant_clank_particle_template[1] = {
#include "data_inc/D_L15_00171448.inc"
};

/* Allocation source name for the record array. */
char D_L15_00171500[23] = {
#include "data_inc/D_L15_00171500.inc"
};

char D_L15_001715A8[18] = {
#include "data_inc/D_L15_001715A8.inc"
};

u16 D_L15_001715BA[3] = {0}; /* D_L15_001715BA */

char D_L15_00171660[13] = {
#include "data_inc/D_L15_00171660.inc"
};

u8 D_L15_0017166D[3] = {0}; /* D_L15_0017166D */

u32 D_L15_00171670[1] = {
#include "data_inc/D_L15_00171670.inc"
};

u32 D_L15_00171674[4] = {
#include "data_inc/D_L15_00171674.inc"
};

u32 D_L15_00171684[1] = {
#include "data_inc/D_L15_00171684.inc"
};

u32 D_L15_00171688[20] = {
#include "data_inc/D_L15_00171688.inc"
};

char D_L15_001716D8[200] = {
#include "data_inc/D_L15_001716D8.inc"
};

char D_L15_001717A0[8] = {
#include "data_inc/D_L15_001717A0.inc"
};

u32 D_L15_001717A8[28] = {
#include "data_inc/D_L15_001717A8.inc"
};

char D_L15_00171818[11] = {
#include "data_inc/D_L15_00171818.inc"
};

u8 D_L15_00171823[5] = {0}; /* D_L15_00171823 */

u32 D_L15_00171828[1] = {
#include "data_inc/D_L15_00171828.inc"
};

u32 D_L15_0017182C[4] = {
#include "data_inc/D_L15_0017182C.inc"
};

u32 D_L15_0017183C[1] = {
#include "data_inc/D_L15_0017183C.inc"
};

u32 D_L15_00171840[20] = {
#include "data_inc/D_L15_00171840.inc"
};

char D_L15_00171928[9] = {
#include "data_inc/D_L15_00171928.inc"
};

u8 D_L15_00171931[7] = {0}; /* D_L15_00171931 */

u32 D_L15_00171938[1] = {
#include "data_inc/D_L15_00171938.inc"
};

u32 D_L15_0017193C[4] = {
#include "data_inc/D_L15_0017193C.inc"
};

u32 D_L15_0017194C[1] = {
#include "data_inc/D_L15_0017194C.inc"
};

u32 D_L15_00171950[20] = {
#include "data_inc/D_L15_00171950.inc"
};

/* Allocation source name for the object. */
char giant_clank_ship_alloc_file[28] = {
#include "data_inc/D_L15_001719A0.inc"
};

u32 D_L15_001719BC[1] = {0}; /* D_L15_001719BC */

/* Virtual table assigned to the last ship component. */
ShipVirtualTable giant_clank_ship_fourth_vtable[1] = {
#include "data_inc/D_L15_001719C0.inc"
};

/* Virtual table assigned to the third object. */
ShipVirtualTable giant_clank_ship_third_vtable[1] = {
#include "data_inc/D_L15_00171A08.inc"
};

/* Virtual table assigned to the second object. */
ShipVirtualTable giant_clank_ship_second_vtable[1] = {
#include "data_inc/D_L15_00171A50.inc"
};

/* Virtual table assigned to the first object. */
ShipVirtualTable giant_clank_ship_first_vtable[1] = {
#include "data_inc/D_L15_00171A98.inc"
};

u16 D_L15_00171AEE[1] = {0}; /* D_L15_00171AEE */

u32 D_L15_00171B2C[1] = {0}; /* D_L15_00171B2C */

/* Last component of the first steering bound. */
f32 giant_clank_steering_bound_z[1] = {
#include "data_inc/D_L15_00171B38.inc"
};

u32 D_L15_00171B3C[1] = {0}; /* D_L15_00171B3C */

u32 D_L15_00171B4C[1] = {0}; /* D_L15_00171B4C */

u32 D_L15_00171B5C[1] = {0}; /* D_L15_00171B5C */

u32 D_L15_00171B6C[1] = {0}; /* D_L15_00171B6C */

u32 D_L15_00171B7C[1] = {0}; /* D_L15_00171B7C */

/* Local offset passed for each member of the trail pair. */
Vec3 giant_clank_trail_pair_offsets[2] = {
#include "data_inc/D_L15_00171BE8.inc"
};

/* Gun setup data starting after the spark identifier. */
u32 D_L15_00171C08[24] = {
#include "data_inc/D_L15_00171C08.inc"
};

/* Default record copied into the owner during reset. */
GiantShipDefaults giant_clank_owner_defaults[1] = {
#include "data_inc/D_L15_00171C68.inc"
};

char D_L15_00171CF8[19] = {
#include "data_inc/D_L15_00171CF8.inc"
};

u8 D_L15_00171D0B[5] = {0}; /* D_L15_00171D0B */

u32 D_L15_00171D10[1] = {
#include "data_inc/D_L15_00171D10.inc"
};

u32 D_L15_00171D14[4] = {
#include "data_inc/D_L15_00171D14.inc"
};

u32 D_L15_00171D24[1] = {
#include "data_inc/D_L15_00171D24.inc"
};

u32 D_L15_00171D28[20] = {
#include "data_inc/D_L15_00171D28.inc"
};

/* Allocation source name for launch state storage. */
char giant_clank_bomber_grid_alloc_file[48] = {
#include "data_inc/D_L15_00171D78.inc"
};

char D_L15_00171DA8[618] = {
#include "data_inc/D_L15_00171DA8.inc"
};

char D_L15_00172090[21] = {
#include "data_inc/D_L15_00172090.inc"
};

u8 D_L15_001720A5[3] = {0}; /* D_L15_001720A5 */

u32 D_L15_001720A8[1] = {
#include "data_inc/D_L15_001720A8.inc"
};

u32 D_L15_001720AC[4] = {
#include "data_inc/D_L15_001720AC.inc"
};

u32 D_L15_001720BC[1] = {
#include "data_inc/D_L15_001720BC.inc"
};

u32 D_L15_001720C0[20] = {
#include "data_inc/D_L15_001720C0.inc"
};

/* Allocation source name for launch state storage. */
char giant_clank_corvette_grid_alloc_file[52] = {
#include "data_inc/D_L15_00172110.inc"
};

u32 D_L15_00172144[1] = {0}; /* D_L15_00172144 */

char D_L15_00172148[958] = {
#include "data_inc/D_L15_00172148.inc"
};

char D_L15_00172580[19] = {
#include "data_inc/D_L15_00172580.inc"
};

u8 D_L15_00172593[5] = {0}; /* D_L15_00172593 */

u32 D_L15_00172598[1] = {
#include "data_inc/D_L15_00172598.inc"
};

u32 D_L15_0017259C[4] = {
#include "data_inc/D_L15_0017259C.inc"
};

u32 D_L15_001725AC[1] = {
#include "data_inc/D_L15_001725AC.inc"
};

u32 D_L15_001725B0[20] = {
#include "data_inc/D_L15_001725B0.inc"
};

/* Allocation source name for launch state storage. */
char giant_clank_lancer_grid_alloc_file[48] = {
#include "data_inc/D_L15_00172600.inc"
};

char D_L15_00172630[648] = {
#include "data_inc/D_L15_00172630.inc"
};

char D_L15_001728B8[8] = {
#include "data_inc/D_L15_001728B8.inc"
};

u32 D_L15_001728C0[28] = {
#include "data_inc/D_L15_001728C0.inc"
};

char D_L15_00172930[17] = {
#include "data_inc/D_L15_00172930.inc"
};

u8 D_L15_00172941[7] = {0}; /* D_L15_00172941 */

u32 D_L15_00172948[1] = {
#include "data_inc/D_L15_00172948.inc"
};

u32 D_L15_0017294C[4] = {
#include "data_inc/D_L15_0017294C.inc"
};

u32 D_L15_0017295C[1] = {
#include "data_inc/D_L15_0017295C.inc"
};

u32 D_L15_00172960[20] = {
#include "data_inc/D_L15_00172960.inc"
};

/* Allocation source name for launch state storage. */
char giant_clank_maxi_grid_alloc_file[44] = {
#include "data_inc/D_L15_001729B0.inc"
};

u32 D_L15_001729DC[1] = {0}; /* D_L15_001729DC */

char D_L15_001729E0[678] = {
#include "data_inc/D_L15_001729E0.inc"
};

char D_L15_00172D00[17] = {
#include "data_inc/D_L15_00172D00.inc"
};

u8 D_L15_00172D11[7] = {0}; /* D_L15_00172D11 */

u32 D_L15_00172D18[1] = {
#include "data_inc/D_L15_00172D18.inc"
};

u32 D_L15_00172D1C[4] = {
#include "data_inc/D_L15_00172D1C.inc"
};

u32 D_L15_00172D2C[1] = {
#include "data_inc/D_L15_00172D2C.inc"
};

u32 D_L15_00172D30[20] = {
#include "data_inc/D_L15_00172D30.inc"
};

/* Allocation source name for launch state storage. */
char giant_clank_mini_grid_alloc_file[44] = {
#include "data_inc/D_L15_00172D80.inc"
};

u32 D_L15_00172DAC[1] = {0}; /* D_L15_00172DAC */

char D_L15_00172DB0[742] = {
#include "data_inc/D_L15_00172DB0.inc"
};

u8 D_L15_001732C5[275] = {
#include "data_inc/D_L15_001732C5.inc"
};

u32 D_L15_00173950[44] = {
#include "data_inc/D_L15_00173950.inc"
};

u32 D_PAL_L15_0015D20C[81] = {
#include "data_inc/D_PAL_L15_0015D20C.inc"
};

u16 D_PAL_L15_0015D4CA[207] = {
#include "data_inc/D_PAL_L15_0015D4CA.inc"
};

u16 D_PAL_L15_0015D66A[207] = {
#include "data_inc/D_PAL_L15_0015D66A.inc"
};

u16 D_PAL_L15_0015D80A[207] = {
#include "data_inc/D_PAL_L15_0015D80A.inc"
};

u16 D_PAL_L15_0015D9CA[207] = {
#include "data_inc/D_PAL_L15_0015D9CA.inc"
};

u16 D_PAL_L15_0015DB6A[207] = {
#include "data_inc/D_PAL_L15_0015DB6A.inc"
};

u32 D_PAL_L15_0015EC74[495] = {
#include "data_inc/D_PAL_L15_0015EC74.inc"
};

u32 D_PAL_L15_00175050[44] = {
#include "data_inc/D_PAL_L15_00175050.inc"
};
