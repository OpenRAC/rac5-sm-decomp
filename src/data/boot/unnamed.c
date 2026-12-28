u32 D_01EDC200[2] = {
#include "data_inc/D_01EDC200.inc"
};

u8 D_01EDC31B[237] = {0}; /* D_01EDC31B */

u8 D_01EDC525[11] = {0}; /* D_01EDC525 */

u16 D_01EDC542[119] = {0}; /* D_01EDC542 */

u8 D_01EDC755[27] = {0}; /* D_01EDC755 */

u16 D_01EDC782[3] = {0}; /* D_01EDC782 */

u16 D_01EDC78A[3] = {0}; /* D_01EDC78A */

u8 D_01EDC799[7] = {0}; /* D_01EDC799 */

u8 D_01EDC7A9[3] = {0}; /* D_01EDC7A9 */

u8 D_01EDC7B5[3] = {0}; /* D_01EDC7B5 */

/* Read and written by the game identifier accessors. */
s32 mcpi_game_id[1] = {0}; /* D_01EDC7D0 */

/* Mailbox created for the local endpoint. */
s32 mcpi_my_msg_box_id[1] = {0}; /* D_01EDC7D4 */

/* Mailbox created for the other endpoint. */
s32 mcpi_their_msg_box_id[1] = {0}; /* D_01EDC7D8 */

/* Updated from the incoming message payload. */
s32 mcpi_load_progress[1] = {0}; /* D_01EDC7DC */

u32 D_01EDC7F4[1] = {0}; /* D_01EDC7F4 */

/* Filled and sent when announcing a new level. */
McpMessagePacket mcpi_new_level_packet[1] = {
#include "data_inc/D_01EDC7F8.inc"
};

u32 D_01EDC810[1] = {0}; /* D_01EDC810 */

/* Cleared during file system initialization and shutdown. */
s32 g_higIoOpenFilesMutex[1] = {0}; /* D_01EDC814 */

/* First word cleared during asynchronous file setup and shutdown. */
s32 g_higIoOpenAsyncFilesMutex[4] = {
#include "data_inc/D_01EDC818.inc"
};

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

u32 D_01EDD02C[609] = {
#include "data_inc/D_01EDD02C.inc"
};

/* Number of static directional lights supplied to lighting setup. */
u32 g_nStaticDirectionalLights[1] = {0}; /* D_01EDD9B0 */

/* Pointer to the static directional light array. */
StaticLightRef g_StaticDirectionalLights[1] = {0}; /* D_01EDD9B4 */

/* Number of static point lights supplied to lighting setup. */
u32 g_nStaticPointLights[1] = {0}; /* D_01EDD9B8 */

/* Pointer to the static point light array. */
StaticLightRef g_StaticPointLights[1] = {0}; /* D_01EDD9BC */

u32 D_01EDD9C4[1] = {0}; /* D_01EDD9C4 */

u8 D_01EDDAA5[3] = {0}; /* D_01EDDAA5 */

u8 D_01EDDAAD[3] = {0}; /* D_01EDDAAD */

/* Current state returned by the state query. */
s32 g_mcpState[1] = {0}; /* D_01EDDAB0 */

/* Requested state waiting to replace the current state. */
s32 g_queuedState[1] = {
#include "data_inc/D_01EDDAB4.inc"
};

u32 D_01EDDABC[3] = {0}; /* D_01EDDABC */

/* First word prevents reloading the multiplayer player resources. */
s32 mcp_multiplayer_wad_loaded[5] = {
#include "data_inc/D_01EDDAF0.inc"
};

u32 D_01EDDB08[6] = {0}; /* D_01EDDB08 */

/* Normal font table installed in the global font state. */
char FontTableNormal[] = {
#include "data_inc/D_01EDDB20.inc"
};

/* Japanese font table installed in the global font state. */
char FontTableJapanNormal[] = {
#include "data_inc/D_01EDDF20.inc"
};

/* Prevents repeated font texture registration. */
u8 mcp_font_textures_registered[1] = {0}; /* D_01EDE320 */

u8 D_01EDE321[3] = {0}; /* D_01EDE321 */

u32 D_01EDE328[2] = {0}; /* D_01EDE328 */

u8 D_01EDE355[3] = {0}; /* D_01EDE355 */

u16 D_01EDE35E[1] = {0}; /* D_01EDE35E */

u32 g_fly_trans_1[1416] = {
#include "data_inc/D_01EDE360.inc"
};

u32 g_fly_trans_2[1416] = {
#include "data_inc/D_01EDF980.inc"
};

u32 g_fly_trans_3[1416] = {
#include "data_inc/D_01EE0FA0.inc"
};

u32 g_fly_trans_4[1416] = {
#include "data_inc/D_01EE25C0.inc"
};

u32 D_01EE3BF4[3] = {0}; /* D_01EE3BF4 */

u32 g_land_trans_1[1416] = {
#include "data_inc/D_01EE3C00.inc"
};

u32 g_land_trans_2[1416] = {
#include "data_inc/D_01EE5220.inc"
};

u32 g_land_trans_3[1416] = {
#include "data_inc/D_01EE6840.inc"
};

u32 g_clank_trans_1[1416] = {
#include "data_inc/D_01EE7E70.inc"
};

u32 g_clank_trans_2[1416] = {
#include "data_inc/D_01EE9490.inc"
};

u32 g_clank_trans_3[1416] = {
#include "data_inc/D_01EEAAB0.inc"
};

u32 g_clank_land_trans_1[1416] = {
#include "data_inc/D_01EEC0E0.inc"
};

u32 g_clank_land_trans_2[1416] = {
#include "data_inc/D_01EED700.inc"
};

u32 g_clank_land_trans_3[1416] = {
#include "data_inc/D_01EEED20.inc"
};

u8 D_01EF037F[1] = {0}; /* D_01EF037F */

u32 D_01EF039C[1] = {0}; /* D_01EF039C */

u32 D_01EF04DC[1] = {0}; /* D_01EF04DC */

u32 D_01EF0574[1] = {0}; /* D_01EF0574 */

u8 D_01EF05C9[3] = {0}; /* D_01EF05C9 */

/* First byte guards fade initialization. */
u8 mcptrans_fade_ready[20] = {
#include "data_inc/D_01EF0650.inc"
};

/* Accumulates elapsed time in the shrink camera callback. */
f32 mcptrans_shrink_camera_time[1] = {0}; /* D_01EF0664 */

/* Subtracted from both spiral angles before wrapping. */
f32 mcptrans_spiral_angle_step[1] = {
#include "data_inc/D_01EF0668.inc"
};

/* Starting size shared by both shrinking spirals. */
f32 mcptrans_spiral_size[1] = {
#include "data_inc/D_01EF066C.inc"
};

/* Color passed when starting the first spiral. */
u32 mcptrans_first_spiral_color[1] = {
#include "data_inc/D_01EF0670.inc"
};

/* Color passed when starting the second spiral. */
u32 mcptrans_second_spiral_color[1] = {
#include "data_inc/D_01EF0674.inc"
};

/* Shared starting point whose height changes during shrink. */
DataVectorSlot mcptrans_spiral_start[1] = {
#include "data_inc/D_01EF0678.inc"
};

/* Both spiral groups use the leading vector as their center. */
SpiralAnchor mcptrans_shrink_spiral_center[1] = {
#include "data_inc/D_01EF0688.inc"
};

/* The ramp lowers the first anchor from this leading height. */
SpiralHeight mcptrans_shrink_start_base_y[1] = {
#include "data_inc/D_01EF069C.inc"
};

/* The ramp lowers the second anchor from this leading height. */
FloatWithTail mcptrans_shrink_center_base_y[1] = {
#include "data_inc/D_01EF06AC.inc"
};

/* Animation copies the same radius to all axes of the leading vector. */
SpiralRadii mcptrans_shrink_spiral_radii[1] = {
#include "data_inc/D_01EF06B8.inc"
};

/* The leading float sets the spiral radius before ramp subtraction. */
FloatWithTail mcptrans_shrink_base_radius[1] = {
#include "data_inc/D_01EF06C8.inc"
};

/* The transition creates and stops this positional sound. */
SoundLink mcptrans_shrink_sound[1] = {0}; /* D_01EF06D4 */

/* Animation adds the sine term to this value before subtracting the ramp. */
f32 mcptrans_shrink_oscillation_base[1] = {
#include "data_inc/D_01EF06E4.inc"
};

/* Multiplies elapsed time to give the sine argument. */
f32 mcptrans_shrink_angular_frequency[1] = {
#include "data_inc/D_01EF06E8.inc"
};

/* Scales the sine term on all axes. */
f32 mcptrans_shrink_amplitude[1] = {
#include "data_inc/D_01EF06EC.inc"
};

/* The ramp stops when the result falls below this threshold. */
f32 mcptrans_shrink_stop_threshold[1] = {
#include "data_inc/D_01EF06F0.inc"
};

u8 D_01EF06F5[3] = {0}; /* D_01EF06F5 */

/* Multiplies elapsed time to give the ramp. */
f32 mcptrans_shrink_ramp_rate[1] = {
#include "data_inc/D_01EF06F8.inc"
};

/* Scales the ramp subtracted from each spiral radius. */
f32 mcptrans_shrink_radius_rate[1] = {
#include "data_inc/D_01EF06FC.inc"
};

/* Scales the ramp subtracted from both trail widths. */
f32 mcptrans_shrink_width_rate[1] = {
#include "data_inc/D_01EF0700.inc"
};

/* Scales the drop in both anchor heights. */
f32 mcptrans_shrink_anchor_rate[1] = {
#include "data_inc/D_01EF0704.inc"
};

/* Prevents restarting the spirals and sound on later frames. */
u8 mcptrans_shrink_active[1] = {0}; /* D_01EF0708 */

u8 D_01EF0709[3] = {0}; /* D_01EF0709 */

/* Animation adds frame time and shutdown clears the timer. */
f32 mcptrans_shrink_elapsed[1] = {0}; /* D_01EF070C */

/* Animation subtracts the leading float from the oscillating value. */
FloatWithTail mcptrans_shrink_ramp[1] = {
#include "data_inc/D_01EF0710.inc"
};

/* Camera updates add the frame interval. */
f32 mcptrans_fall_camera_time[1] = {0}; /* D_01EF071C */

u32 D_01EF072C[1] = {0}; /* D_01EF072C */

/* Animation advances the destination along the depth axis at this rate. */
f32 mcptrans_fall_z_speed[1] = {
#include "data_inc/D_01EF073C.inc"
};

/* Animation multiplies this rate by frame time to advance the angle. */
f32 mcptrans_fall_rotation_rate[1] = {
#include "data_inc/D_01EF0740.inc"
};

/* Prevents restarting the sound on later frames. */
u8 mcptrans_fall_active[1] = {0}; /* D_01EF0748 */

u8 D_01EF0749[3] = {0}; /* D_01EF0749 */

/* The transition creates and stops this positional sound. */
SoundLink mcptrans_fall_sound[1] = {0}; /* D_01EF074C */

/* Added to the particle count on each emitter update. */
f32 mcptrans_fall_speck_rate[1] = {
#include "data_inc/D_01EF0750.inc"
};

u32 D_01EF0754[1] = {0}; /* D_01EF0754 */

/* The first three components center the emission box. */
Vec4 mcptrans_fall_speck_center[1] = {
#include "data_inc/D_01EF0758.inc"
};

/* The emitter adds and subtracts the first three components to form box bounds. */
Vec4 mcptrans_fall_speck_half_extent[1] = {
#include "data_inc/D_01EF0768.inc"
};

/* The emitter reads particle ranges and the drawing routine uses fade speed and opacity. */
StreckParameters mcptrans_fall_speck_parameters[1] = {
#include "data_inc/D_01EF0778.inc"
};

/* Animation passes this motion to the streak particle system. */
Vec3 mcptrans_fall_drag[1] = {
#include "data_inc/D_01EF07A8.inc"
};

/* The leading float carries fractional particles to the next update. */
FloatWithTail mcptrans_fall_speck_remainder[1] = {
#include "data_inc/D_01EF07B8.inc"
};

/* Camera updates add the frame interval. */
f32 mcptrans_dream_camera_time[1] = {0}; /* D_01EF07C4 */

/* The transition creates and stops this positional sound. */
SoundLink mcptrans_dream_sound[1] = {0}; /* D_01EF07C8 */

u32 D_01EF07CC[1] = {0}; /* D_01EF07CC */

/* Animation multiplies this rate by frame time to advance the angle. */
f32 mcptrans_dream_rotation_rate[1] = {
#include "data_inc/D_01EF07DC.inc"
};

/* Animation adds the sine term to this value before subtracting the ramp. */
f32 mcptrans_dream_oscillation_base[1] = {
#include "data_inc/D_01EF07E4.inc"
};

/* Multiplies elapsed time to give the sine argument. */
f32 mcptrans_dream_angular_frequency[1] = {
#include "data_inc/D_01EF07E8.inc"
};

/* Scales the sine term on all axes. */
f32 mcptrans_dream_amplitude[1] = {
#include "data_inc/D_01EF07EC.inc"
};

u8 D_01EF07F1[3] = {0}; /* D_01EF07F1 */

/* Multiplies elapsed time to give the ramp. */
f32 mcptrans_dream_ramp_rate[1] = {
#include "data_inc/D_01EF07F4.inc"
};

/* Prevents restarting the sound on later frames. */
u8 mcptrans_dream_active[1] = {0}; /* D_01EF07F8 */

u8 D_01EF07F9[3] = {0}; /* D_01EF07F9 */

/* Added to the particle count on each emitter update. */
f32 mcptrans_dream_speck_rate[1] = {
#include "data_inc/D_01EF07FC.inc"
};

/* The first three components center the emission box. */
Vec4 mcptrans_dream_speck_center[1] = {
#include "data_inc/D_01EF0800.inc"
};

/* The emitter adds and subtracts the first three components to form box bounds. */
Vec4 mcptrans_dream_speck_half_extent[1] = {
#include "data_inc/D_01EF0810.inc"
};

/* The emitter reads particle ranges and the drawing routine uses fade speed and opacity. */
StreckParameters mcptrans_dream_speck_parameters[1] = {
#include "data_inc/D_01EF0820.inc"
};

/* Animation adds frame time before computing the sine term. */
f32 mcptrans_dream_elapsed[1] = {0}; /* D_01EF0850 */

/* Animation subtracts this offset from the oscillating value. */
f32 mcptrans_dream_ramp[1] = {0}; /* D_01EF0854 */

/* Animation passes this motion to the streak particle system. */
Vec3 mcptrans_dream_drag[1] = {
#include "data_inc/D_01EF0858.inc"
};

/* The leading float carries fractional particles to the next update. */
FloatWithTail mcptrans_dream_speck_remainder[1] = {
#include "data_inc/D_01EF0864.inc"
};

/* Particle initialization sets this flag after the first call. */
u8 g_TexturesLoaded[1] = {0}; /* D_01EF0D9C */

u8 D_01EF0D9D[19] = {0}; /* D_01EF0D9D */

/* The loader takes this byte count for the grey texture. */
u32 GreyTexture_Size[1] = {
#include "data_inc/D_01EF0DB0.inc"
};

u32 D_01EF0DB4[3] = {0}; /* D_01EF0DB4 */

/* The loader takes the address of this block as grey texture input. */
u8 GreyTexture_Data[12] = {
#include "data_inc/D_01EF0DC0.inc"
};

u32 D_01EF0DCC[150] = {
#include "data_inc/D_01EF0DCC.inc"
};

/* Initialization stores the handle of the grey texture. */
u32 g_TEXMGR_GreyTexture[1] = {0}; /* D_01EF1028 */

u8 D_01EF1035[3] = {0}; /* D_01EF1035 */

u8 D_01EF104D[3] = {0}; /* D_01EF104D */

/* A nonzero intensity selects the vignette pass. */
u8 g_RENDEREFFECT_VIGNETTE_Intensity[1] = {0}; /* D_01EF1054 */

/* A nonzero intensity selects the bloom pass. */
u8 g_RENDEREFFECT_BLOOM_Intensity[1] = {
#include "data_inc/D_01EF1055.inc"
};

u8 D_01EF1059[3] = {0}; /* D_01EF1059 */

u8 D_01EF1095[3] = {0}; /* D_01EF1095 */

/* The leading float scales both distances in the fog calculation. */
FloatWithTail fog_distance_scale[1] = {
#include "data_inc/D_01EF1098.inc"
};

u32 D_01EF10B4[1] = {0}; /* D_01EF10B4 */

u8 D_01EF10B9[3] = {0}; /* D_01EF10B9 */

u16 D_01EF10C2[3] = {0}; /* D_01EF10C2 */

u8 D_01EF10E9[3] = {0}; /* D_01EF10E9 */

u8 D_01EF10F5[11] = {0}; /* D_01EF10F5 */

u32 D_01EF110C[4433] = {
#include "data_inc/D_01EF110C.inc"
};

/* Texture scale and offset setters update separate coordinate pairs. */
GuTextureTransform gu_texture_transform[1] = {
#include "data_inc/D_01EF5650.inc"
};

/* Set when either texture scale or offset changes. */
u8 gu_texture_transform_dirty[1] = {
#include "data_inc/D_01EF5660.inc"
};

u8 D_01EF5661[7] = {0}; /* D_01EF5661 */

/* The graphics color setter stores its packed argument here. */
u32 boot_gu_current_color[1] = {0}; /* D_01EF5668 */

u32 D_01EF566C[1] = {0}; /* D_01EF566C */

/* Stack setup copies the leading matrix to the last stack. */
GuScreenMatrix gu_screen_matrix[1] = {
#include "data_inc/D_01EF5670.inc"
};

u32 D_01EF56B8[2] = {0}; /* D_01EF56B8 */

u8 D_01EF5700[1] = {0}; /* D_01EF5700 */

u16 D_01EF5702[5] = {0}; /* D_01EF5702 */

u8 D_01EF5715[3] = {0}; /* D_01EF5715 */

u8 D_01EF5721[15] = {0}; /* D_01EF5721 */

/* A pending buffer request records its allocation size here. */
u32 G_buffer_cache_size[1] = {0}; /* D_01EF57AC */

/* Cache updates install or clear the allocated buffer pointer. */
BufferPointer G_buffer_cache_ptr[1] = {0}; /* D_01EF57B0 */

u32 D_01EF57B8[1] = {0}; /* D_01EF57B8 */

u32 D_01EF57C0[2] = {0}; /* D_01EF57C0 */

/* The batch builder reads the leading view index. */
u8 g_ALPHASORT_CurrentView[16] = {
#include "data_inc/D_01EF5840.inc"
};

u8 D_01EF5851[19] = {0}; /* D_01EF5851 */

/* Lighting initialization stores the loaded shadow texture handle. */
s32 G_ShadowBlobHandle[1] = {
#include "data_inc/D_01EF586C.inc"
};

/* Reset clears the directional light count. */
s32 G_nDynamicDirectionalLights[1] = {0}; /* D_01EF5874 */

/* Reset clears the spot light count. */
s32 G_nDynamicSpotLights[1] = {0}; /* D_01EF5878 */

/* Frame start records the display list counter as the light packet base. */
s32 g_LIGHTPacketBuffer[1] = {0}; /* D_01EF58AC */

/* Frame start initializes the write position from the display list counter. */
s32 g_LIGHTPacketPtr[1] = {0}; /* D_01EF58B0 */

/* Frame start records the available space for lighting packets. */
s32 g_LIGHTPacketBufferSpaceLeft[1] = {0}; /* D_01EF58B4 */

u32 D_01EF58B8[1] = {0}; /* D_01EF58B8 */

/* The leading pointer selects supplied visibility planes or the defaults. */
ClipPlaneData g_pCurrentClipPlanes[1] = {
#include "data_inc/D_01EF58C8.inc"
};

/* Animation initialization stores the number of cursor pool configurations. */
s32 anim_cursor_pool_count[1] = {0}; /* D_01EF58E8 */

/* Buffer swaps retain the largest allocation total. */
u32 g_JointBufferSpaceUsedMax[1] = {0}; /* D_01EF58EC */

/* Joint matrix allocation advances this byte offset with alignment. */
u32 g_JointBufferSpaceUsed[1] = {0}; /* D_01EF58F0 */

/* Swapping toggles the index used for joint matrix allocation. */
s32 g_JointMatrixActiveBuffer[1] = {0}; /* D_01EF58F4 */

/* Allocation checks the requested space against this buffer size. */
u32 g_JointMatrixBufferSize[1] = {
#include "data_inc/D_01EF58F8.inc"
};

/* Animation startup resets the leading detail level. */
s32 g_animLODLevel[4] = {
#include "data_inc/D_01EF58FC.inc"
};

u8 D_01EF5919[1] = {0}; /* D_01EF5919 */

/* Selects the row of offsets for the current screen mode. */
s32 hud_offset_mode[1] = {0}; /* D_01EF5930 */

u32 D_01EF5934[1] = {0}; /* D_01EF5934 */

/* Each screen mode has a row of offsets indexed by interface element. */
HudOffsetRow sg_HudOffsetData[9] = {
#include "data_inc/D_01EF5938.inc"
};

/* The converter looks up punctuation and space by adjusted character index. */
AsciiSpecialEntry ascii_special[34] = {
#include "data_inc/D_01EF5C08.inc"
};

/* The converter adds the character offset to the base for digits or letters. */
AsciiRangeEntry ascii_sjis_ranges[4] = {
#include "data_inc/D_01EF5C90.inc"
};

u8 D_01EF5CA1[7] = {0}; /* D_01EF5CA1 */

/* Processor timing subtracts this frame start time from the system clock. */
SystemTimeWords g_CPUTimeStart[1] = {0}; /* D_01EF5CA8 */

/* Graphics timing subtracts this frame start time from the system clock. */
SystemTimeWords g_GPUTimeStart[1] = {0}; /* D_01EF5CB0 */

/* Circular index into the frame timing arrays. */
u32 STAT_nFrames[1] = {0}; /* D_01EF5CB8 */

/* Frame completion saves the index before advancing it. */
s32 STAT_nLastFrame[1] = {0}; /* D_01EF5CBC */

/* Graphics completion stores the latest display list usage. */
u32 STAT_LastDListUsage[1] = {0}; /* D_01EF5CC0 */

/* Graphics completion retains the largest display list usage seen. */
u32 STAT_MaxDListUsage[1] = {0}; /* D_01EF5CC4 */

/* Frame completion subtracts the leading timestamp before replacing it. */
FrameTimeData previous_frame_time[1] = {
#include "data_inc/D_01EF5CC8.inc"
};

/* Page coordinates select a block for full word texture reads. */
s32 block32[32] = {
#include "data_inc/D_01EF5D20.inc"
};

/* Local coordinates select a word within the texture column. */
s32 columnWord32[16] = {
#include "data_inc/D_01EF5DA0.inc"
};

/* Page coordinates select a block for halfword texture reads. */
s32 block16[32] = {
#include "data_inc/D_01EF5DE0.inc"
};

/* Local coordinates select a word containing the requested halfword. */
s32 columnWord16[32] = {
#include "data_inc/D_01EF5E60.inc"
};

/* Local coordinates select the halfword within that word. */
s32 columnHalf16[32] = {
#include "data_inc/D_01EF5EE0.inc"
};

/* Page coordinates select a block for byte texture writes. */
s32 block8[32] = {
#include "data_inc/D_01EF5F60.inc"
};

/* Column parity selects a row of word offsets for byte writes. */
TextureWordRow columnWord8[2] = {
#include "data_inc/D_01EF5FE0.inc"
};

/* Local coordinates select the byte within a word. */
s32 columnByte8[64] = {
#include "data_inc/D_01EF61E0.inc"
};

/* Page coordinates select a block for packed nibble writes. */
s32 block4[32] = {
#include "data_inc/D_01EF62E0.inc"
};

/* Column parity selects a row of word offsets for nibble writes. */
TextureNibbleWordRow columnWord4[2] = {
#include "data_inc/D_01EF6360.inc"
};

/* The low bit selects the nibble and the remaining bits select the byte. */
s32 columnByte4[129] = {
#include "data_inc/D_01EF6760.inc"
};

u8 D_01EF6965[3] = {0}; /* D_01EF6965 */

/* Stores the result of fixing sound signatures in the global archive. */
u32 global_wad_sound_bank[1] = {0}; /* D_01EF6974 */

/* Upload saves this bank handle and release unloads it. */
s32 transition_bank_handle[1] = {0}; /* D_01EF6978 */

/* Copied from the second transition asset header. */
u32 transition_bank_header_word[1] = {0}; /* D_01EF697C */

/* The sound signature fixup receives this address from the transition asset. */
u32 transition_bank_data[1] = {0}; /* D_01EF6980 */

/* Sound initialization reads the archive index into this buffer. */
BufferPointer g_VagWadBuffer[1] = {0}; /* D_01EF6994 */

/* Binary search uses the entry array after the count word. */
BufferPointer g_VagWadEntries[1] = {0}; /* D_01EF6998 */

/* Sets the upper bound of the sound signature search. */
s32 g_VagWadEntryCount[1] = {0}; /* D_01EF699C */

/* Music playback adds track offsets to this starting sector. */
u32 g_VAGWADLOC[1] = {
#include "data_inc/D_01EF69A0.inc"
};

/* The output setter compares the requested mode with this saved mode. */
s32 g_soundOutputMode[1] = {
#include "data_inc/D_01EF69B0.inc"
};

/* Sound queries expose the positional array only while locked. */
u8 positional_array_locked[1] = {0}; /* D_01EF69B4 */

u8 D_01EF69B5[3] = {0}; /* D_01EF69B5 */

/* Transition loading passes this allocated buffer to the archive splitter. */
BufferPointer g_IOP_Buffer[1] = {0}; /* D_01EF69B8 */

/* Prevents repeated sound initialization. */
s32 sound_initialized[1] = {0}; /* D_01EF69C0 */

/* Positional pause requests store their state here. */
s32 g_SoundsPaused[1] = {0}; /* D_01EF69C4 */

u32 D_01EF69EC[3] = {0}; /* D_01EF69EC */

/* Each successful video memory allocation advances this count. */
s32 vram_allocation_count[1] = {0}; /* D_01EF6A18 */

/* Allocation returns this offset then advances it by the reserved space. */
u32 vram_next_offset[1] = {0}; /* D_01EF6A1C */

/* Enables vertical blank waits during buffer swaps. */
u8 vram_wait_vblank[1] = {
#include "data_inc/D_01EF6A20.inc"
};

u8 D_01EF6A21[3] = {0}; /* D_01EF6A21 */

/* The leading count determines whether the swap waits another vertical blank. */
s32 vram_last_vcount[7] = {
#include "data_inc/D_01EF6A24.inc"
};

/* Both display lists share this allocation at successive offsets. */
BufferPointer g_dlibBuffer[1] = {0}; /* D_01EF6A40 */

u32 D_01EF6A44[3] = {0}; /* D_01EF6A44 */

/* Direct display list setup passes the leading register tag. */
RegisterTagData registerGifTag[1] = {
#include "data_inc/D_01EF6A50.inc"
};

/* The expected reply count locates the final completion marker. */
s32 gAwaitingInts[1] = {0}; /* D_01EF6A7C */

/* Reading the last local load error clears it. */
s32 gLocalLoadError[1] = {0}; /* D_01EF6A80 */

/* The sound flush routine calls this function on read completion. */
u32 gCdCallback[1] = {0}; /* D_01EF6A88 */

/* The flush routine checks this read request before dispatching its callback. */
s32 gSSRead[1] = {0}; /* D_01EF6A8C */

/* The flush routine clears this flag after handling the abort reply. */
s32 gLoadingFromFS[1] = {0}; /* D_01EF6A94 */

u32 D_01EF6AC4[1] = {0}; /* D_01EF6AC4 */

/* Sound flushing calls this function with the abort reply and then clears it. */
u32 snd_abort_callback[1] = {0}; /* D_01EF6ADC */

/* The leading signed argument accompanies the abort reply in the callback. */
s32 snd_abort_argument[4] = {0}; /* D_01EF6AE0 */

/* Remembers whether the last completed reply used the synchronous buffer. */
s32 snd_reply_status[1] = {
#include "data_inc/D_01EF6AF4.inc"
};

/* Advanced before each call through the global destructor list. */
u32 boot_global_destructor_cursor[1] = {
#include "data_inc/D_01EF6AF8.inc"
};

u32 D_01EF6AFC[18] = {
#include "data_inc/D_01EF6AFC.inc"
};

u32 D_01EF6B44[18] = {
#include "data_inc/D_01EF6B44.inc"
};

u32 D_01EF6B94[380] = {
#include "data_inc/D_01EF6B94.inc"
};

u32 D_01EF7188[228] = {
#include "data_inc/D_01EF7188.inc"
};

u32 D_01EF751C[40] = {
#include "data_inc/D_01EF751C.inc"
};

u32 D_01EF75BC[21] = {
#include "data_inc/D_01EF75BC.inc"
};

u32 D_01EF7610[226] = {
#include "data_inc/D_01EF7610.inc"
};

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiv[1] = {0}; /* D_01EF7998 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tix[1] = {0}; /* D_01EF79A0 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __til[1] = {0}; /* D_01EF79A8 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tii[1] = {0}; /* D_01EF79B0 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tis[1] = {0}; /* D_01EF79B8 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tib[1] = {0}; /* D_01EF79C0 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tic[1] = {0}; /* D_01EF79C8 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiw[1] = {0}; /* D_01EF79D0 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tir[1] = {0}; /* D_01EF79D8 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tid[1] = {0}; /* D_01EF79E0 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tif[1] = {0}; /* D_01EF79E8 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUi[1] = {0}; /* D_01EF79F0 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUl[1] = {0}; /* D_01EF79F8 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUx[1] = {0}; /* D_01EF7A00 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUs[1] = {0}; /* D_01EF7A08 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUc[1] = {0}; /* D_01EF7A10 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiSc[1] = {0}; /* D_01EF7A18 */

u32 D_01EF7A20[286] = {
#include "data_inc/D_01EF7A20.inc"
};

/* The graphics parameter getter returns the address of this storage. */
s32 gs_parameters[8] = {
#include "data_inc/D_01EFAEE0.inc"
};

/* The channel number selects the address returned by the DMA getter. */
DmaChannelAddress dch[14] = {
#include "data_inc/D_01EFAF00.inc"
};

/* The sound system setter calls this factory with the driver. */
u32 bink_sound_factory[1] = {0}; /* D_01EFAF78 */

u32 D_01EFAF9C[1] = {0}; /* D_01EFAF9C */

/* The memory setter supplies this optional allocation function. */
u32 rad_allocator[1] = {0}; /* D_01EFB034 */

/* The allocator copies this word into the header before the returned pointer. */
u32 rad_allocation_header[1] = {0}; /* D_01EFB038 */

u32 D_01EFB03C[1] = {0}; /* D_01EFB03C */

u32 D_01EFB058[2] = {0}; /* D_01EFB058 */

u32 D_01EFC1B4[1] = {0}; /* D_01EFC1B4 */

u32 D_01EFC1CC[1] = {0}; /* D_01EFC1CC */

u32 D_01EFC1D4[1] = {0}; /* D_01EFC1D4 */

u32 D_01EFC24C[1] = {0}; /* D_01EFC24C */

u32 D_01EFC6D0[6] = {0}; /* D_01EFC6D0 */

/* Previous command number printed when the special command channel is busy. */
s32 cd_last_scmd[1] = {0}; /* D_01EFC718 */

/* Previous command number printed when the normal command channel is busy. */
s32 cd_last_ncmd[1] = {0}; /* D_01EFC71C */

/* Distinguishes the old and new disc ready paths. */
s32 _sceCd_old_module[1] = {
#include "data_inc/D_01EFC740.inc"
};

/* Copy of the incoming disc callback number. */
s32 sceCdCbfunc_number[1] = {0}; /* D_01EFC764 */

u32 D_01EFC768[6] = {0}; /* D_01EFC768 */

/* Reply buffer for the normal disc ready command. */
s32 _sceCd_ncmdrdata[32] = {0}; /* D_01EFC780 */

u32 D_01EFD8C4[3] = {0}; /* D_01EFD8C4 */

u32 D_01EFD910[268] = {0}; /* D_01EFD910 */

/* Reply buffer for the disc ready service. */
s32 _sceCd_rcmdrdata[64] = {0}; /* D_01EFE180 */

/* Command number for the media mode request. */
s32 cd_mmode_command[1] = {
#include "data_inc/D_01EFE2A8.inc"
};

/* Size in bytes sent with the media mode command. */
s32 cd_mmode_send_size[1] = {
#include "data_inc/D_01EFE2AC.inc"
};

/* First entry gives the media mode reply size in bytes. */
s32 cd_mmode_reply_sizes[6] = {
#include "data_inc/D_01EFE2B0.inc"
};

/* Thread identifier used when shutting down the memory card library. */
s32 mc_worker_thread[1] = {
#include "data_inc/D_01EFE2D4.inc"
};

/* Parity lookup indexed by each input byte. */
u8 ecc_byte_parity[256] = {
#include "data_inc/D_01EFE2D8.inc"
};

u16 D_01EFE428[3] = {
#include "data_inc/D_01EFE428.inc"
};

/* First byte supplies the summer time setting on development hardware. */
u8 scf_summer_time_default[2] = {0}; /* D_01EFE42E */

/* Starts with the cached system identifier checked for development hardware. */
SystemIdentifierStorage scf_identifier_storage[1] = {
#include "data_inc/D_01EFE430.inc"
};

u32 D_01EFE730[108] = {
#include "data_inc/D_01EFE730.inc"
};

u32 D_01EFE8E0[108] = {
#include "data_inc/D_01EFE8E0.inc"
};

/* Digit characters indexed by the remainder after division by the radix. */
char itoa_digits[37] = {
#include "data_inc/D_01EFEA98.inc"
};

u8 D_01EFEABD[3] = {0}; /* D_01EFEABD */

/* Free space threshold for trimming the heap. */
u32 __malloc_trim_threshold[2] = {
#include "data_inc/D_01EFEED8.inc"
};

u32 D_01EFEEEC[1] = {0}; /* D_01EFEEEC */

u32 D_01EFEF2C[1] = {0}; /* D_01EFEF2C */

u32 __ps2_klibinfo__[3] = {
#include "data_inc/D_01EFEF30.inc"
};

/* First word tracks terminal initialization for reads and writes. */
u32 tty_init_state[2] = {
#include "data_inc/D_01EFEF40.inc"
};

/* Identifier returned after starting the library helper thread. */
s32 kernel_helper_thread[1] = {0}; /* D_01EFEF48 */

/* Semaphore acquired and released by the file service lock routines. */
s32 fs_lock_sema[1] = {
#include "data_inc/D_01EFEFE4.inc"
};

/* Checked before allocating memory from the remote heap. */
s32 iop_heap_bind_state[1] = {
#include "data_inc/D_01EFEFF4.inc"
};

/* Alternate signature pointer for module service version checks. */
u32 module_alternate_signature[1] = {
#include "data_inc/D_01EFEFFC.inc"
};

u32 D_01EFF004[1] = {0}; /* D_01EFF004 */

/* Secondary semaphore created during runtime startup. */
s32 __sce_eh_sema_id[1] = {0}; /* D_01EFF01C */

/* Bytes copied to kernel memory by program execution setup. */
u8 exec_kernel_image[1960] = {
#include "data_inc/D_01EFF020.inc"
};

/* System call slots and handlers used during program execution setup. */
KernelCallEntry SysExecPS2Entry[3] = {
#include "data_inc/D_01EFF7C8.inc"
};

/* First block copied by alarm initialization. */
u8 alarm_kernel_image[1856] = {
#include "data_inc/D_01EFF7E8.inc"
};

/* Second block copied by alarm initialization. */
u8 alarm_aux_image[40] = {
#include "data_inc/D_01EFFF28.inc"
};

/* System call slots and handlers used by alarm setup. */
KernelCallEntry alarm_kernel_calls[8] = {
#include "data_inc/D_01EFFF50.inc"
};

/* Starts with the head pointer updated when unlinking the first timer. */
TimerStateTail timer_queue_storage[1] = {
#include "data_inc/D_01EFFFA8.inc"
};

u32 D_01F00000[188] = {
#include "data_inc/D_01F00000.inc"
};

u32 _kTLBRefillHandler[2] = {0}; /* D_01F002F0 */

u32 _kDebugHandler[16] = {0}; /* D_01F002F8 */

u32 D_01F0033C[1] = {0}; /* D_01F0033C */

u32 TLBInfo[7] = {
#include "data_inc/D_01F005F0.inc"
};

/* Constructor list traversed at program startup. */
u32 __CTOR_LIST__[48] = {
#include "data_inc/D_01F0060C.inc"
};

/* Destructor list used at program termination. */
u32 __DTOR_LIST__[5] = {
#include "data_inc/D_01F006CC.inc"
};

u32 simple_vu_code_microcode[68] = {
#include "data_inc/D_01F00710.inc"
};

u32 D_01F00820[436] = {
#include "data_inc/D_01F00820.inc"
};

u32 D_01F00EF0[348] = {
#include "data_inc/D_01F00EF0.inc"
};

u32 D_01F01460[472] = {
#include "data_inc/D_01F01460.inc"
};

u32 D_01F01BC0[180] = {
#include "data_inc/D_01F01BC0.inc"
};

u32 D_01F01E90[288] = {
#include "data_inc/D_01F01E90.inc"
};

u32 D_01F02310[788] = {
#include "data_inc/D_01F02310.inc"
};

u32 D_01F02F60[344] = {
#include "data_inc/D_01F02F60.inc"
};

u32 D_01F034C0[880] = {
#include "data_inc/D_01F034C0.inc"
};

u32 D_01F04280[828] = {
#include "data_inc/D_01F04280.inc"
};

u32 D_01F04F70[100] = {
#include "data_inc/D_01F04F70.inc"
};

u32 D_01F05100[72] = {
#include "data_inc/D_01F05100.inc"
};

u32 D_01F05220[788] = {
#include "data_inc/D_01F05220.inc"
};

u32 D_01F05E70[232] = {
#include "data_inc/D_01F05E70.inc"
};

u32 D_01F06210[340] = {
#include "data_inc/D_01F06210.inc"
};

u32 D_01F06760[340] = {
#include "data_inc/D_01F06760.inc"
};

u32 D_01F06CB0[284] = {
#include "data_inc/D_01F06CB0.inc"
};

u32 D_01F07120[376] = {
#include "data_inc/D_01F07120.inc"
};

u32 D_01F07700[308] = {
#include "data_inc/D_01F07700.inc"
};

u32 D_01F07BD0[332] = {
#include "data_inc/D_01F07BD0.inc"
};

u32 D_01F08100[948] = {
#include "data_inc/D_01F08100.inc"
};

u32 D_01F08FD0[988] = {
#include "data_inc/D_01F08FD0.inc"
};

u32 D_01F09F40[868] = {
#include "data_inc/D_01F09F40.inc"
};

char D_01F1BE80[10] = {
#include "data_inc/D_01F1BE80.inc"
};

u16 D_01F1BE8A[63] = {
#include "data_inc/D_01F1BE8A.inc"
};

u8 D_01F1BF1B[5] = {0}; /* D_01F1BF1B */

u8 D_01F1BF23[13] = {0}; /* D_01F1BF23 */

u32 D_01F1BF94[1] = {0}; /* D_01F1BF94 */

u16 D_01F1BF9A[3] = {0}; /* D_01F1BF9A */

u32 D_01F1BFA0[20] = {
#include "data_inc/D_01F1BFA0.inc"
};

u32 D_01F1BFF0[24] = {
#include "data_inc/D_01F1BFF0.inc"
};

u32 D_01F1C050[50] = {
#include "data_inc/D_01F1C050.inc"
};

/* Command line token tested before setting the IM flag. */
char cmd_im_option[3] = {
#include "data_inc/D_01F1C118.inc"
};

u8 D_01F1C11B[5] = {0}; /* D_01F1C11B */

/* Command line token tested after the IM option. */
char cmd_ctf_option[4] = {
#include "data_inc/D_01F1C120.inc"
};

u32 D_01F1C124[3] = {0}; /* D_01F1C124 */

u32 D_01F1C130[58] = {
#include "data_inc/D_01F1C130.inc"
};

/* Name supplied when creating the first message box. */
char mcpi_first_box_name[10] = {
#include "data_inc/D_01F1C218.inc"
};

u16 D_01F1C222[3] = {0}; /* D_01F1C222 */

/* Name supplied when creating the second message box. */
char mcpi_second_box_name[11] = {
#include "data_inc/D_01F1C228.inc"
};

u8 D_01F1C233[125] = {
#include "data_inc/D_01F1C233.inc"
};

/* Host prefix skipped during filename expansion. */
char umd_host_prefix[5] = {
#include "data_inc/D_01F1C2B0.inc"
};

u8 D_01F1C2B5[3] = {0}; /* D_01F1C2B5 */

/* Disc prefix skipped during filename expansion. */
char umd_disc_prefix[6] = {
#include "data_inc/D_01F1C2B8.inc"
};

u16 D_01F1C2BE[1] = {0}; /* D_01F1C2BE */

/* Disc device prefix for paths copied directly. */
char umd_disc_device[8] = {
#include "data_inc/D_01F1C2C0.inc"
};

/* Host device prefix tested before rewriting a project path. */
char umd_host_device[7] = {
#include "data_inc/D_01F1C2C8.inc"
};

u8 D_01F1C2CF[1] = {0}; /* D_01F1C2CF */

/* Project directory prefix replaced during host path expansion. */
char umd_host_project_prefix[32] = {
#include "data_inc/D_01F1C2D0.inc"
};

/* Joins the replacement prefix and the rest of the filename. */
char umd_path_format[5] = {
#include "data_inc/D_01F1C2F0.inc"
};

u8 D_01F1C2F5[3] = {0}; /* D_01F1C2F5 */

u16 D_01F1C332[2103] = {
#include "data_inc/D_01F1C332.inc"
};

u32 D_01F1D3A0[656] = {
#include "data_inc/D_01F1D3A0.inc"
};

u32 D_01F1DDE0[24] = {
#include "data_inc/D_01F1DDE0.inc"
};

u32 D_01F1DE40[50] = {
#include "data_inc/D_01F1DE40.inc"
};

/* Formats the other message box identifier for module startup. */
char mcp_their_box_format[8] = {
#include "data_inc/D_01F1DF08.inc"
};

/* Formats the local message box identifier for module startup. */
char mcp_my_box_format[8] = {
#include "data_inc/D_01F1DF10.inc"
};

/* Formats the current thread identifier for module startup. */
char mcp_thread_format[8] = {
#include "data_inc/D_01F1DF18.inc"
};

/* Formats the address of the globals for module startup. */
char mcp_globals_format[7] = {
#include "data_inc/D_01F1DF20.inc"
};

u8 D_01F1DF27[137] = {
#include "data_inc/D_01F1DF27.inc"
};

/* Image path passed to the input and output processor reboot. */
char app_iop_reboot_path[21] = {
#include "data_inc/D_01F1DFB0.inc"
};

u8 D_01F1DFC5[3] = {0}; /* D_01F1DFC5 */

/* Device used for file system initialization and construction. */
char app_filesystem_device[8] = {
#include "data_inc/D_01F1DFC8.inc"
};

/* Name supplied when initializing the configured device. */
char app_filesystem_name[12] = {
#include "data_inc/D_01F1DFD0.inc"
};

u32 D_01F1DFDC[1] = {0}; /* D_01F1DFDC */

/* Path passed to the file system builder. */
char app_filesystem_path[2] = {
#include "data_inc/D_01F1DFE0.inc"
};

u16 D_01F1DFE2[79] = {
#include "data_inc/D_01F1DFE2.inc"
};

u32 D_01F1E080[22] = {
#include "data_inc/D_01F1E080.inc"
};

u32 D_01F1E0E4[1] = {0}; /* D_01F1E0E4 */

u32 D_01F1E0F4[1] = {0}; /* D_01F1E0F4 */

u32 D_01F1E104[1] = {0}; /* D_01F1E104 */

u32 D_01F1E114[1] = {0}; /* D_01F1E114 */

u32 D_01F1E1B4[1] = {0}; /* D_01F1E1B4 */

u32 D_01F1E25C[1] = {0}; /* D_01F1E25C */

u32 D_01F1E304[1] = {0}; /* D_01F1E304 */

u32 g_identityMatrix43[12] = {
#include "data_inc/D_01F1E6A8.inc"
};

/* Starts with the vector copied into the first sound record. */
SoundVectorBlock g_zeroVec3[1] = {0}; /* D_01F1E6D8 */

/* Allocation source name for particle startup blocks. */
char particle_post_init_source[15] = {
#include "data_inc/D_01F1E928.inc"
};

u8 D_01F1E937[17] = {
#include "data_inc/D_01F1E937.inc"
};

/* Source name passed to the particle allocation routines. */
char particle_allocation_source[15] = {
#include "data_inc/D_01F1E948.inc"
};

u8 D_01F1E957[1] = {0}; /* D_01F1E957 */

/* Defaults indexed by the low flag bits when the caller supplies no override. */
s32 particle_default_callbacks[38] = {
#include "data_inc/D_01F1E968.inc"
};

/* Starts with texture signatures copied into the particle lookup by slot. */
ParticleSignatureBlock particle_texture_signatures[1] = {
#include "data_inc/D_01F1EA00.inc"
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
