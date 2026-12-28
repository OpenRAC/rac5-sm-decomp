/* Names hashed to populate the single name skin entries. */
HeroSkinEntry hero_skin_entry_source[7] = {
#include "data_inc/D_01EDC828.inc"
};

/* Names hashed to populate the grouped skin entries. */
HeroSkinGroup hero_skin_group_source[13] = {
#include "data_inc/D_01EDC8D0.inc"
};

/* Initialized with signatures and installed in the global skin table. */
HeroSkinEntry hero_skin_entries[7] = {
#include "data_inc/D_01EDCC10.inc"
};

/* Group signatures initialized before publishing the table. */
McpHeroSkinTable hero_skin_groups[1] = {
#include "data_inc/D_01EDCCB8.inc"
};

/* Pointer to the static directional light array. */
DataAddress g_StaticDirectionalLights[1] = {0}; /* D_01EDD9B4 */

/* Number of static point lights supplied to lighting setup. */
u32 g_nStaticPointLights[1] = {0}; /* D_01EDD9B8 */

/* Pointer to the static point light array. */
DataAddress g_StaticPointLights[1] = {0}; /* D_01EDD9BC */

/* Local module filenames indexed by level. */
TextAddress localLevelExecs[26] = {
#include "data_inc/D_01EDD9C8.inc"
};

/* Default module filenames indexed by level. */
TextAddress levelExecs[26] = {
#include "data_inc/D_01EDDA30.inc"
};

/* Requested state waiting to replace the current state. */
s32 g_queuedState[1] = {
#include "data_inc/D_01EDDAB4.inc"
};

/* Level index used to choose the module filename. */
s32 g_LevelToLaunch[1] = {
#include "data_inc/D_01EDDAE4.inc"
};

/* Cleared by the level loading thread. */
s32 g_LevelLauncherState[1] = {0}; /* D_01EDDAEC */

/* Normal font table installed in the global font state. */
char FontTableNormal[] = {
#include "data_inc/D_01EDDB20.inc"
};

/* Japanese font table installed in the global font state. */
char FontTableJapanNormal[] = {
#include "data_inc/D_01EDDF20.inc"
};

/* Points to the camera selected by index. */
DataAddress camera_current[1] = {
#include "data_inc/D_01EDE330.inc"
};

/* First word bounds the camera reset and update loops. */
s32 camera_initialized_count[4] = {
#include "data_inc/D_01EDE334.inc"
};

/* Suppresses the alternate skyboard drawing path while in space. */
u8 g_bSkyboardInSpace[1] = {0}; /* D_01EF05C8 */

/* Opacity used to draw the planet name. */
f32 g_planetTextAlpha[1] = {0}; /* D_01EF05CC */

/* Ship exhaust uses the engine index to select joint and particle settings. */
ShipExhaustData EngineParts[1] = {
#include "data_inc/D_01EF0870.inc"
};

/* Clank exhaust selects particle settings and a joint matrix by engine index. */
TransitionExhaustData clank_trans_exhaust[1] = {
#include "data_inc/D_01EF0B78.inc"
};

/* Skyboard exhaust selects particle settings and a joint matrix by engine index. */
TransitionExhaustData skyboard_trans_exhaust[1] = {
#include "data_inc/D_01EF0C60.inc"
};

/* The leading handle selects the registered system for spiral groups. */
s32 shrink_beam_handle[2] = {
#include "data_inc/D_01EF0D74.inc"
};

/* The edge blur pass requires this flag. */
u8 g_RENDEREFFECT_SWIRLY_Active[1] = {0}; /* D_01EF1058 */

/* Extends each side of the blur grid by this distance. */
f32 swirly_grid_margin[1] = {
#include "data_inc/D_01EF1064.inc"
};

/* Cleared after generating the initial film noise strands. */
u8 film_noise_init_pending[1] = {
#include "data_inc/D_01EF10F4.inc"
};

/* Graphics setup passes this flag to display initialization. */
u8 g_bProgressive[1] = {0}; /* D_01EF5720 */

/* The leading resource count supplies the next mesh handle. */
u32 gENG_nResources[7] = {
#include "data_inc/D_01EF5818.inc"
};

/* The batch builder reads the leading view index. */
u8 g_ALPHASORT_CurrentView[16] = {
#include "data_inc/D_01EF5840.inc"
};

/* Reset clears the point light count used by the lighting loop. */
s32 G_nDynamicPointLights[1] = {0}; /* D_01EF5870 */

/* Reset clears the directional light count. */
s32 G_nDynamicDirectionalLights[1] = {0}; /* D_01EF5874 */

/* The leading pointer selects supplied visibility planes or the defaults. */
AddressBlock28 g_pCurrentClipPlanes[1] = {
#include "data_inc/D_01EF58C8.inc"
};

/* Animation initialization stores the number of cursor pool configurations. */
s32 anim_cursor_pool_count[1] = {0}; /* D_01EF58E8 */

/* Animation startup resets the leading detail level. */
s32 g_animLODLevel[4] = {
#include "data_inc/D_01EF58FC.inc"
};

/* Selects the row of offsets for the current screen mode. */
s32 hud_offset_mode[1] = {0}; /* D_01EF5930 */

u32 D_01EF5934[1] = {0}; /* D_01EF5934 */

/* Each screen mode has a row of offsets indexed by interface element. */
HudOffsetRow sg_HudOffsetData[9] = {
#include "data_inc/D_01EF5938.inc"
};

/* Processor timing subtracts this frame start time from the system clock. */
SystemTimeWords g_CPUTimeStart[1] = {0}; /* D_01EF5CA8 */

/* Upload saves this bank handle and release unloads it. */
s32 transition_bank_handle[1] = {0}; /* D_01EF6978 */

/* Copied from the second transition asset header. */
u32 transition_bank_header_word[1] = {0}; /* D_01EF697C */

/* The sound signature fixup receives this address from the transition asset. */
u32 transition_bank_data[1] = {0}; /* D_01EF6980 */

/* Transition asset searches use this compacted archive pointer. */
DataAddress G_TransitionWadCompacted[1] = {0}; /* D_01EF6984 */

/* Binary search uses the entry array after the count word. */
DataAddress g_VagWadEntries[1] = {0}; /* D_01EF6998 */

/* Sets the upper bound of the sound signature search. */
s32 g_VagWadEntryCount[1] = {0}; /* D_01EF699C */

/* Camera reset restores the vertical aspect multiplier. */
f32 g_YAspectMultiplier[1] = {
#include "data_inc/D_01EF69D8.inc"
};

/* Scales the selected aspect ratio for horizontal field of view. */
f32 g_AspectRatioMult[1] = {
#include "data_inc/D_01EF69DC.inc"
};

/* Reading the last local load error clears it. */
s32 gLocalLoadError[1] = {0}; /* D_01EF6A80 */

/* Prevents overlapping bank loads while a reply is pending. */
s32 gLoadBusy[1] = {0}; /* D_01EF6AC0 */

u32 D_01EF6AC4[1] = {0}; /* D_01EF6AC4 */

/* The leading callback and argument are saved during bank loading and cleared on reply. */
SoundLoadData gLoadReturnDef[1] = {0}; /* D_01EF6AC8 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUi[1] = {0}; /* D_01EF79F0 */

/* Module lookup traverses the chain from the leading pointer. */
AddressBlock60 dll_list_head[1] = {
#include "data_inc/D_01EFAEA4.inc"
};

/* The channel number selects the address returned by the DMA getter. */
DataAddress dch[14] = {
#include "data_inc/D_01EFAF00.inc"
};

/* Controller initialization sets this flag and shutdown clears it. */
u32 pad_initialized[1] = {0}; /* D_01EFAF38 */

/* Enables controller version and transfer failure messages. */
s32 pad_diagnostics[1] = {
#include "data_inc/D_01EFAF3C.inc"
};

/* Controller updates copy the leading state into the suspend field. */
PadSuspendData pad_suspend_flag[1] = {
#include "data_inc/D_01EFAF44.inc"
};

/* Counts nested completion calls for reads satisfied from the cache. */
s32 rad_cached_read_callback_depth[1] = {0}; /* D_01EFC1C8 */

/* Address of the next byte written by formatted output. */
u32 vfprintf_buffer_cursor[1] = {
#include "data_inc/D_01EFEAC4.inc"
};

/* Address of the next byte written by integer formatted output. */
u32 vfiprintf_buffer_cursor[1] = {
#include "data_inc/D_01EFEACC.inc"
};

/* First word tracks terminal initialization for reads and writes. */
u32 tty_init_state[2] = {
#include "data_inc/D_01EFEF40.inc"
};

char D_01F1BE8A[126] = {
#include "data_inc/D_01F1BE8A.inc"
};

/* Command line token tested after the IM option. */
char cmd_ctf_option[4] = {
#include "data_inc/D_01F1C120.inc"
};

char D_01F1C233[125] = {
#include "data_inc/D_01F1C233.inc"
};

/* Joins the replacement prefix and the rest of the filename. */
char umd_path_format[5] = {
#include "data_inc/D_01F1C2F0.inc"
};

u8 D_01F1C2F5[3] = {0}; /* D_01F1C2F5 */

char D_01F1C332[4206] = {
#include "data_inc/D_01F1C332.inc"
};

BootStringPoolBlock D_01F1D3A0[1] = {
#include "data_inc/D_01F1D3A0.inc"
};

BootDispatchTransitionFrame transition_frame_switch_targets[1] = {
#include "data_inc/D_01F1DDE0.inc"
};

BootDispatchStartLevelTransition start_level_transition_switch_targets[1] = {
#include "data_inc/D_01F1DE40.inc"
};

char D_01F1DF27[137] = {
#include "data_inc/D_01F1DF27.inc"
};

/* Image path passed to the input and output processor reboot. */
char app_iop_reboot_path[21] = {
#include "data_inc/D_01F1DFB0.inc"
};

char D_01F1DFE2[158] = {
#include "data_inc/D_01F1DFE2.inc"
};

/* Starts with the up vector copied into the trail basis. */
VectorBlock G_UpVector[1] = {
#include "data_inc/D_01F1E6E8.inc"
};

/* Allocation source name for particle startup blocks. */
char particle_post_init_source[15] = {
#include "data_inc/D_01F1E928.inc"
};

char D_01F1E937[17] = {
#include "data_inc/D_01F1E937.inc"
};

/* Source name passed to the particle allocation routines. */
char particle_allocation_source[15] = {
#include "data_inc/D_01F1E948.inc"
};

u8 D_01F1E957[1] = {0}; /* D_01F1E957 */

/* Block size in bytes by mode used to compute particle capacity. */
s32 particle_block_sizes[4] = {
#include "data_inc/D_01F1E958.inc"
};

/* Defaults indexed by the low flag bits when the caller supplies no override. */
s32 particle_default_callbacks[38] = {
#include "data_inc/D_01F1E968.inc"
};

u16 D_01F1EDDA[111] = {
#include "data_inc/D_01F1EDDA.inc"
};

u32 D_01F1EEB8[54] = {
#include "data_inc/D_01F1EEB8.inc"
};

/* Formats the module path from the supplied module name. */
char system_iop_path_format[19] = {
#include "data_inc/D_01F1EF90.inc"
};

char D_01F1EFEF[313] = {
#include "data_inc/D_01F1EFEF.inc"
};

/* Source name used for animation allocations. */
char animation_allocation_source[21] = {
#include "data_inc/D_01F1F370.inc"
};

char D_01F1F385[451] = {
#include "data_inc/D_01F1F385.inc"
};

/* Main archive loaded into the global state. */
char global_wad_path[19] = {
#include "data_inc/D_01F1FE50.inc"
};

u8 D_01F1FE63[5] = {0}; /* D_01F1FE63 */

/* Additional archive loaded alongside the global archive. */
char global_wad_secondary_path[19] = {
#include "data_inc/D_01F1FE68.inc"
};

/* Source name passed to aligned archive allocations. */
char global_wad_allocation_source[25] = {
#include "data_inc/D_01F1FE80.inc"
};

/* Main archive loaded for transitions. */
char transition_wad_path[15] = {
#include "data_inc/D_01F1FEA0.inc"
};

u8 D_01F1FEAF[1] = {0}; /* D_01F1FEAF */

/* Additional archive loaded for transitions. */
char transition_wad_secondary_path[15] = {
#include "data_inc/D_01F1FEB0.inc"
};

/* Main player archive selected for the alternate type. */
char player_wad_alternate_path[15] = {
#include "data_inc/D_01F1FED0.inc"
};

u8 D_01F1FEDF[1] = {0}; /* D_01F1FEDF */

/* Secondary player archive selected for the alternate type. */
char player_wad_alternate_secondary_path[15] = {
#include "data_inc/D_01F1FEE0.inc"
};

char D_01F1FEEF[17] = {
#include "data_inc/D_01F1FEEF.inc"
};

/* Main player archive for the remaining types. */
char player_wad_default_path[15] = {
#include "data_inc/D_01F1FF00.inc"
};

u8 D_01F1FF0F[1] = {0}; /* D_01F1FF0F */

/* Secondary player archive for the remaining types. */
char player_wad_default_secondary_path[15] = {
#include "data_inc/D_01F1FF10.inc"
};

u8 D_01F1FF1F[1] = {0}; /* D_01F1FF1F */

/* Access mode used when reading the player archive header. */
char player_wad_open_mode[3] = {
#include "data_inc/D_01F1FF20.inc"
};

/* File opened during sound system initialization. */
char scream_init_path[17] = {
#include "data_inc/D_01F1FFB0.inc"
};

/* File access mode used during sound system initialization. */
char scream_init_mode[3] = {
#include "data_inc/D_01F1FFC8.inc"
};

char D_01F1FFDF[289] = {
#include "data_inc/D_01F1FFDF.inc"
};

BootDispatchPixelModeToPsm pixel_mode_to_psm_switch_targets[1] = {
#include "data_inc/D_01F20120.inc"
};

BootDispatchExecuteCfaInsn execute_cfa_insn_switch_targets[1] = {
#include "data_inc/D_01F20850.inc"
};

/* Reports the loaded module and its table entry. */
char sn_dll_loaded_format[38] = {
#include "data_inc/D_01F20C38.inc"
};

u16 D_01F20C5E[1] = {0}; /* D_01F20C5E */

char D_01F20C60[22] = {
#include "data_inc/D_01F20C60.inc"
};

u16 D_01F20C76[5] = {0}; /* D_01F20C76 */

u32 D_01F20CF4[1] = {0}; /* D_01F20CF4 */

DataAddress simp_mix_switch_targets[16] = {
#include "data_inc/D_01F25F80.inc"
};

u32 D_01F26464[1] = {0}; /* D_01F26464 */

u32 D_01F26474[1] = {0}; /* D_01F26474 */

u16 D_01F264E6[1] = {0}; /* D_01F264E6 */

u8 D_01F26531[7] = {0}; /* D_01F26531 */

u32 D_01F2654C[1] = {0}; /* D_01F2654C */

u8 D_01F26561[7] = {0}; /* D_01F26561 */

/* File opened to read the system identifier. */
char scf_identifier_path[12] = {
#include "data_inc/D_01F266F0.inc"
};

u32 D_01F266FC[1] = {0}; /* D_01F266FC */

BootDispatchSvfscanf svfscanf_switch_targets[1] = {
#include "data_inc/D_01F26720.inc"
};

/* Prints the assertion and its source location to standard error. */
char assert_failure_format[43] = {
#include "data_inc/D_01F26B90.inc"
};

u8 D_01F26BBB[5] = {0}; /* D_01F26BBB */

char D_01F26BC0[7] = {
#include "data_inc/D_01F26BC0.inc"
};

char D_01F26CC0[5] = {
#include "data_inc/D_01F26CC0.inc"
};

char D_01F26CC5[27] = {
#include "data_inc/D_01F26CC5.inc"
};

BootDispatchVfprintf vfprintf_switch_targets[1] = {
#include "data_inc/D_01F26CE0.inc"
};

char D_01F26D70[49] = {
#include "data_inc/D_01F26D70.inc"
};

u8 D_01F26DA1[447] = {
#include "data_inc/D_01F26DA1.inc"
};

char D_01F26F60[49] = {
#include "data_inc/D_01F26F60.inc"
};

u8 D_01F26F91[447] = {
#include "data_inc/D_01F26F91.inc"
};

/* Written when the pushback buffer is full. */
char ungetc_full_message[68] = {
#include "data_inc/D_01F27368.inc"
};

u32 D_01F273AC[1] = {0}; /* D_01F273AC */

/* Reports the image supplied for reboot. */
char sif_reboot_format[25] = {
#include "data_inc/D_01F27A90.inc"
};

u8 D_PAL_01F26DA1[447] = {
#include "data_inc/D_PAL_01F26DA1.inc"
};
