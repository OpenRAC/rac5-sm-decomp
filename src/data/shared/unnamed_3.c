u32 D_L01_001F44AC[1] = {0}; /* D_L01_001F44AC */

u32 D_L01_001F44C0[1] = {
#include "data_inc/D_L01_001F44C0.inc"
};

u32 D_L01_001F44C4[13] = {
#include "data_inc/D_L01_001F44C4.inc"
};

u8 D_L01_001F44FD[55] = {
#include "data_inc/D_L01_001F44FD.inc"
};

/* Cleared by the reset routine. */
u8 D_L01_001F454F[5] = {
#include "data_inc/D_L01_001F454F.inc"
};

u16 D_L01_001F455E[1] = {0}; /* D_L01_001F455E */

/* Played at the preview position when opening the sound test. */
ResolvedSoundSlot sound_test_open_sound[1] = {0}; /* D_L01_001F4560 */

u16 D_L01_001F45EA[1] = {0}; /* D_L01_001F45EA */

/* Sound setup caches this pointer for positional playback. */
ResolvedSoundSlot D_L01_001F460C[1] = {0}; /* D_L01_001F460C */

u32 D_L01_001F461C[1] = {0}; /* D_L01_001F461C */

u8 D_L01_001F4631[7] = {0}; /* D_L01_001F4631 */

u32 D_L01_001F468C[1] = {0}; /* D_L01_001F468C */

u32 D_L01_001F4700[1] = {0}; /* D_L01_001F4700 */

u32 D_L01_001F4754[1] = {0}; /* D_L01_001F4754 */

/* The leading float is reset and passed as the animation time. */
FloatSettingBlock D_L01_001F4820[1] = {
#include "data_inc/D_L01_001F4820.inc"
};

u8 D_L01_001F48BD[3] = {0}; /* D_L01_001F48BD */

/* First use creates the pool used for spawning objects. */
s32 spawn_pool_id[2] = {
#include "data_inc/D_L01_001F4A5C.inc"
};

/* Reset clears the pool and allocation marks the first unused slot. */
EffectPoolSlot effect_pool_slots[64] = {0}; /* D_L01_001F4A70 */

/* Reset clears the count and allocation checks it against the slot capacity. */
u32 effect_pool_count[3] = {
#include "data_inc/D_L01_001F6070.inc"
};

/* Created only when the cached particle handle is invalid. */
s32 D_L01_001F60A4[1] = {
#include "data_inc/D_L01_001F60A4.inc"
};

/* Created on demand and passed with the angle and tag. */
s32 D_L01_001F60C8[3] = {
#include "data_inc/D_L01_001F60C8.inc"
};

/* Controls an extra call during oriented sprite submission. */
u8 D_L01_001F60E4[8] = {
#include "data_inc/D_L01_001F60E4.inc"
};

/* Saved pointer used to detect a change of object list */
u32 object_tint_owner[1] = {0}; /* D_L01_001F611C */

/* First word compared with the current object pointer before pruning */
s32 D_L01_001F6120[8] = {
#include "data_inc/D_L01_001F6120.inc"
};

/* Optional callback invoked during object processing */
u32 object_event_callback[1] = {0}; /* D_L01_001F6154 */

/* Callback read before visiting an object */
u32 object_visit_callback[1] = {0}; /* D_L01_001F6158 */

u16 D_L01_001F616E[1] = {0}; /* D_L01_001F616E */

u32 D_L01_001F6174[1] = {0}; /* D_L01_001F6174 */

/* Matrix loaded for object drawing */
ObjectDrawMatrix object_draw_matrix[1] = {
#include "data_inc/D_L01_001F6178.inc"
};

/* Scales the displacement along the surface normal */
f32 marker_normal_scale[1] = {
#include "data_inc/D_L01_001F61E4.inc"
};

/* Set on the first marker pass */
u8 D_L01_001F61E8[1] = {0}; /* D_L01_001F61E8 */

u8 D_L01_001F61E9[3] = {0}; /* D_L01_001F61E9 */

/* Sound pointer cached and returned through the second argument */
u32 cached_sound_lookup[1] = {0}; /* D_L01_001F61FC */

/* First byte guards the cached sound lookup */
u8 sound_lookup_initialized[] = {
#include "data_inc/D_L01_001F6200.inc"
};

u16 D_L01_001F624A[3] = {0}; /* D_L01_001F624A */

u8 D_L01_001F6261[3] = {0}; /* D_L01_001F6261 */

/* Largest cursor seen when swapping joint buffers */
u32 joint_buffer_space_used_max[1] = {0}; /* D_L01_001F627C */

/* Offset advanced by aligned joint buffer allocations */
u32 joint_buffer_space_used[1] = {0}; /* D_L01_001F6280 */

/* Toggles when the joint matrix buffers swap */
s32 joint_matrix_active_buffer[1] = {0}; /* D_L01_001F6284 */

/* Limit checked before reserving joint buffer space */
u32 joint_matrix_buffer_size[1] = {
#include "data_inc/D_L01_001F6288.inc"
};

u8 D_L01_001F62A1[7] = {0}; /* D_L01_001F62A1 */

/* Fallback direction copied for the shadow camera */
Vec3 shadow_fallback_direction[1] = {
#include "data_inc/D_L01_001F62A8.inc"
};

u32 D_L01_001F62B4[1] = {0}; /* D_L01_001F62B4 */

u8 D_L01_001F62D9[3] = {0}; /* D_L01_001F62D9 */

/* Probably the directional light count cleared with the point light count */
s32 dynamic_directional_light_count[1] = {0}; /* D_L01_001F62E4 */

/* Probably the spot light count cleared with the point light count */
s32 dynamic_spot_light_count[1] = {0}; /* D_L01_001F62E8 */

/* Initial command address saved at the start of the lighting pass */
s32 light_packet_buffer[1] = {0}; /* D_L01_001F634C */

/* Pointer advanced to the next lighting command */
u32 light_packet_ptr[1] = {0}; /* D_L01_001F6350 */

/* Remaining space reduced by the aligned command size */
s32 light_packet_buffer_space_left[1] = {0}; /* D_L01_001F6354 */

/* Saved cursor used to measure command size */
u32 light_packet_start[1] = {0}; /* D_L01_001F6358 */

/* Word offset advanced by the rounded allocation size */
u32 draw_buffer_word_cursor[1] = {0}; /* D_L01_001F6374 */

/* Word offset used to form a packed buffer address */
u32 packed_buffer_word_cursor[1] = {0}; /* D_L01_001F6378 */

/* First word toggles the bank used for packed addresses */
s32 packed_buffer_selector[2] = {
#include "data_inc/D_L01_001F637C.inc"
};

/* First byte cleared with the slot tables */
u8 D_L01_001F6384[16] = {
#include "data_inc/D_L01_001F6384.inc"
};

/* Guards the call to particle setup */
s8 particle_setup_done[1] = {0}; /* D_L01_001F6394 */

u8 D_L01_001F6395[3] = {0}; /* D_L01_001F6395 */

u16 D_L01_001F63DA[1] = {0}; /* D_L01_001F63DA */

/* Size passed to the orthographic shadow camera */
f32 shadow_projection_size[1] = {
#include "data_inc/D_L01_001F63F4.inc"
};

/* Lift passed to the shadow camera */
f32 shadow_camera_lift[1] = {
#include "data_inc/D_L01_001F63F8.inc"
};

u32 D_L01_001F63FC[1] = {0}; /* D_L01_001F63FC */

/* Matrix loaded during shadow drawing */
Matrix shadow_pass_matrix[1] = {
#include "data_inc/D_L01_001F6400.inc"
};

/* Palette sampled randomly for the blur effect */
s32 edge_blur_colors[4] = {
#include "data_inc/D_L01_001F6440.inc"
};

/* First float accumulates elapsed time for the edge blur */
BlurClock edge_blur_clock[1] = {
#include "data_inc/D_L01_001F6450.inc"
};

u8 D_L01_001F6465[3] = {0}; /* D_L01_001F6465 */

/* First word gives the size for both initial texture registrations. */
s32 grey_texture_size[4] = {
#include "data_inc/D_L01_001F64A0.inc"
};

/* Source registered as the default and grey textures. */
char grey_texture_data[12] = {
#include "data_inc/D_L01_001F64B0.inc"
};

u32 D_L01_001F64BC[149] = {
#include "data_inc/D_L01_001F64BC.inc"
};

/* Starts with horizontal and vertical texture scales and may include a dirty flag. */
u32 texture_transform[] = {
#include "data_inc/D_L01_001F6710.inc"
};

/* Set after changing the texture transform. */
u8 texture_transform_dirty[1] = {
#include "data_inc/D_L01_001F6720.inc"
};

u8 D_L01_001F6721[3] = {0}; /* D_L01_001F6721 */

u32 D_L01_001F6724[1] = {0}; /* D_L01_001F6724 */

/* Packed color saved by the graphics color setter. */
u32 gu_current_color[1] = {0}; /* D_L01_001F6728 */

u32 D_L01_001F672C[1] = {0}; /* D_L01_001F672C */

/* Frame timestamp subtracted from the CPU completion time. */
u32 cpu_time_start[2] = {0}; /* D_L01_001F6730 */

/* Frame timestamp subtracted from the graphics completion time. */
u32 gpu_time_start[2] = {0}; /* D_L01_001F6738 */

/* Circular index for frame timing samples. */
u32 stat_frame_index[1] = {0}; /* D_L01_001F6740 */

/* Previous timing sample index saved at frame end. */
s32 stat_last_frame[1] = {0}; /* D_L01_001F6744 */

/* Latest display list usage reported on graphics completion. */
u32 stat_last_dlist_usage[1] = {0}; /* D_L01_001F6748 */

/* Largest display list usage reported on graphics completion. */
u32 stat_max_dlist_usage[1] = {0}; /* D_L01_001F674C */

/* Starts with the timestamp used to measure the next frame interval. */
u32 stat_previous_frame_time[8] = {
#include "data_inc/D_L01_001F6750.inc"
};

u8 D_L01_001F67B0[1] = {0}; /* D_L01_001F67B0 */

u16 D_L01_001F67B2[7] = {0}; /* D_L01_001F67B2 */

/* Quadword submitted before uploading microcode. */
u32 microcode_setup_packet[4] = {
#include "data_inc/D_L01_001F67C0.inc"
};

/* Start of the upload address table indexed by microcode. */
u32 microcode_table[1] = {0}; /* D_L01_001F67E0 */

u32 D_L01_001F67E4[1] = {0}; /* D_L01_001F67E4 */

u32 D_L01_001F67E8[1] = {0}; /* D_L01_001F67E8 */

u32 D_L01_001F67EC[1] = {0}; /* D_L01_001F67EC */

u32 D_L01_001F67F0[1] = {0}; /* D_L01_001F67F0 */

u32 D_L01_001F67F4[1] = {0}; /* D_L01_001F67F4 */

u32 D_L01_001F67F8[1] = {0}; /* D_L01_001F67F8 */

u32 D_L01_001F67FC[1] = {0}; /* D_L01_001F67FC */

u32 D_L01_001F6800[1] = {0}; /* D_L01_001F6800 */

u32 D_L01_001F6804[1] = {0}; /* D_L01_001F6804 */

u32 D_L01_001F6808[1] = {0}; /* D_L01_001F6808 */

u32 D_L01_001F680C[1] = {0}; /* D_L01_001F680C */

u32 D_L01_001F6810[1] = {0}; /* D_L01_001F6810 */

u32 D_L01_001F6814[1] = {0}; /* D_L01_001F6814 */

u32 D_L01_001F6818[1] = {0}; /* D_L01_001F6818 */

u32 D_L01_001F681C[1] = {0}; /* D_L01_001F681C */

u32 D_L01_001F6820[1] = {0}; /* D_L01_001F6820 */

u32 D_L01_001F6824[1] = {0}; /* D_L01_001F6824 */

u32 D_L01_001F6828[1] = {0}; /* D_L01_001F6828 */

u32 D_L01_001F682C[1] = {0}; /* D_L01_001F682C */

u32 D_L01_001F6830[1] = {0}; /* D_L01_001F6830 */

u32 D_L01_001F6834[1] = {0}; /* D_L01_001F6834 */

u32 D_L01_001F6838[1] = {0}; /* D_L01_001F6838 */

u32 D_L01_001F683C[1] = {0}; /* D_L01_001F683C */

/* Second texture handle created from the same source. */
s32 texmgr_grey_texture[1] = {0}; /* D_L01_001F6898 */

u8 D_L01_001F689D[3] = {0}; /* D_L01_001F689D */

u32 D_L01_001F68A4[1] = {0}; /* D_L01_001F68A4 */

/* Tint selected for the two view draw pass */
u32 split_view_tint[1] = {0}; /* D_L01_001F68B4 */

/* Scales the camera projection for the current window */
f32 camera_window_scale[1] = {
#include "data_inc/D_L01_001F68B8.inc"
};

u8 D_L01_001F68BD[3] = {0}; /* D_L01_001F68BD */

/* First byte tested by the map predicate */
u8 D_L01_001F68DC[1] = {0}; /* D_L01_001F68DC */

u8 D_L01_001F68DD[3] = {0}; /* D_L01_001F68DD */

/* Mode index within the current map slot */
s32 map_view_mode[1] = {0}; /* D_L01_001F68E4 */

/* First byte cleared after successfully loading the additional map image. */
u8 map_extra_image_pending[] = {
#include "data_inc/D_L01_001F68E9.inc"
};

/* First byte set when obtaining a map buffer and cleared on release. */
u8 map_buffer_in_use[] = {
#include "data_inc/D_L01_001F68EB.inc"
};

u32 D_L01_001F68EC[1] = {0}; /* D_L01_001F68EC */

char D_L01_001F68F0[6] = {
#include "data_inc/D_L01_001F68F0.inc"
};

u16 D_L01_001F68F6[1] = {0}; /* D_L01_001F68F6 */

char D_L01_001F68F8[6] = {
#include "data_inc/D_L01_001F68F8.inc"
};

u16 D_L01_001F68FE[1] = {0}; /* D_L01_001F68FE */

char D_L01_001F6900[7] = {
#include "data_inc/D_L01_001F6900.inc"
};

u8 D_L01_001F6907[1] = {0}; /* D_L01_001F6907 */

char D_L01_001F6908[6] = {
#include "data_inc/D_L01_001F6908.inc"
};

u16 D_L01_001F690E[1] = {0}; /* D_L01_001F690E */

char D_L01_001F6910[7] = {
#include "data_inc/D_L01_001F6910.inc"
};

u8 D_L01_001F6917[1] = {0}; /* D_L01_001F6917 */

char D_L01_001F6918[6] = {
#include "data_inc/D_L01_001F6918.inc"
};

u16 D_L01_001F691E[1] = {0}; /* D_L01_001F691E */

char D_L01_001F6920[6] = {
#include "data_inc/D_L01_001F6920.inc"
};

u16 D_L01_001F6926[1] = {0}; /* D_L01_001F6926 */

char D_L01_001F6928[7] = {
#include "data_inc/D_L01_001F6928.inc"
};

u8 D_L01_001F692F[1] = {0}; /* D_L01_001F692F */

char D_L01_001F6930[7] = {
#include "data_inc/D_L01_001F6930.inc"
};

u8 D_L01_001F6937[1] = {0}; /* D_L01_001F6937 */

char D_L01_001F6938[6] = {
#include "data_inc/D_L01_001F6938.inc"
};

u16 D_L01_001F693E[1] = {0}; /* D_L01_001F693E */

char D_L01_001F6940[7] = {
#include "data_inc/D_L01_001F6940.inc"
};

u8 D_L01_001F6947[1] = {0}; /* D_L01_001F6947 */

char D_L01_001F6948[7] = {
#include "data_inc/D_L01_001F6948.inc"
};

u8 D_L01_001F694F[1] = {0}; /* D_L01_001F694F */

char D_L01_001F6950[6] = {
#include "data_inc/D_L01_001F6950.inc"
};

u16 D_L01_001F6956[1] = {0}; /* D_L01_001F6956 */

u32 D_L01_001F6958[1] = {
#include "data_inc/D_L01_001F6958.inc"
};

u32 D_L01_001F695C[44] = {
#include "data_inc/D_L01_001F695C.inc"
};

u32 D_L01_001F6A0C[1] = {
#include "data_inc/D_L01_001F6A0C.inc"
};

u32 D_L01_001F6A10[14] = {
#include "data_inc/D_L01_001F6A10.inc"
};

u32 D_L01_001F6A48[1] = {
#include "data_inc/D_L01_001F6A48.inc"
};

u32 D_L01_001F6A4C[29] = {
#include "data_inc/D_L01_001F6A4C.inc"
};

u32 D_L01_001F6AC0[1] = {
#include "data_inc/D_L01_001F6AC0.inc"
};

u32 D_L01_001F6AC4[29] = {
#include "data_inc/D_L01_001F6AC4.inc"
};

u32 D_L01_001F6B38[2] = {0}; /* D_L01_001F6B38 */

u32 D_L01_001F6B40[13] = {0}; /* D_L01_001F6B40 */

u32 D_L01_001F6B74[1] = {
#include "data_inc/D_L01_001F6B74.inc"
};

u32 D_L01_001F6B78[14] = {
#include "data_inc/D_L01_001F6B78.inc"
};

u32 D_L01_001F6BB0[1] = {
#include "data_inc/D_L01_001F6BB0.inc"
};

u32 D_L01_001F6BB4[29] = {
#include "data_inc/D_L01_001F6BB4.inc"
};

u32 D_L01_001F6C28[1] = {
#include "data_inc/D_L01_001F6C28.inc"
};

u32 D_L01_001F6C2C[44] = {
#include "data_inc/D_L01_001F6C2C.inc"
};

u32 D_L01_001F6CDC[1] = {
#include "data_inc/D_L01_001F6CDC.inc"
};

u32 D_L01_001F6CE0[44] = {
#include "data_inc/D_L01_001F6CE0.inc"
};

u32 D_L01_001F6D90[1] = {
#include "data_inc/D_L01_001F6D90.inc"
};

u32 D_L01_001F6D94[14] = {
#include "data_inc/D_L01_001F6D94.inc"
};

u32 D_L01_001F6DCC[1] = {
#include "data_inc/D_L01_001F6DCC.inc"
};

u32 D_L01_001F6DD0[14] = {
#include "data_inc/D_L01_001F6DD0.inc"
};

u32 D_L01_001F6E08[1] = {
#include "data_inc/D_L01_001F6E08.inc"
};

u32 D_L01_001F6E0C[14] = {
#include "data_inc/D_L01_001F6E0C.inc"
};

u32 D_L01_001F6E44[1] = {
#include "data_inc/D_L01_001F6E44.inc"
};

u32 D_L01_001F6E48[44] = {
#include "data_inc/D_L01_001F6E48.inc"
};

u32 D_L01_001F6EF8[1] = {
#include "data_inc/D_L01_001F6EF8.inc"
};

u32 D_L01_001F6EFC[14] = {
#include "data_inc/D_L01_001F6EFC.inc"
};

u32 D_L01_001F6F34[1] = {
#include "data_inc/D_L01_001F6F34.inc"
};

u32 D_L01_001F6F38[29] = {
#include "data_inc/D_L01_001F6F38.inc"
};

u32 D_L01_001F6FAC[1] = {
#include "data_inc/D_L01_001F6FAC.inc"
};

u32 D_L01_001F6FB0[18] = {
#include "data_inc/D_L01_001F6FB0.inc"
};

u32 D_L01_001F6FF8[2] = {0}; /* D_L01_001F6FF8 */

u32 D_L01_001F7000[24] = {0}; /* D_L01_001F7000 */

u32 D_L01_001F706C[1] = {
#include "data_inc/D_L01_001F706C.inc"
};

u32 D_L01_001F7070[2] = {0}; /* D_L01_001F7070 */

u32 D_L01_001F7078[1] = {
#include "data_inc/D_L01_001F7078.inc"
};

u32 D_L01_001F707C[1] = {
#include "data_inc/D_L01_001F707C.inc"
};

u32 D_L01_001F7080[1] = {0}; /* D_L01_001F7080 */

u32 D_L01_001F7084[1] = {
#include "data_inc/D_L01_001F7084.inc"
};

u32 D_L01_001F7088[2] = {0}; /* D_L01_001F7088 */

u32 D_L01_001F7090[1] = {
#include "data_inc/D_L01_001F7090.inc"
};

u32 D_L01_001F7094[1] = {
#include "data_inc/D_L01_001F7094.inc"
};

u32 D_L01_001F7098[1] = {0}; /* D_L01_001F7098 */

u32 D_L01_001F709C[1] = {
#include "data_inc/D_L01_001F709C.inc"
};

u32 D_L01_001F70A0[2] = {0}; /* D_L01_001F70A0 */

u32 D_L01_001F70A8[1] = {
#include "data_inc/D_L01_001F70A8.inc"
};

u32 D_L01_001F70AC[2] = {0}; /* D_L01_001F70AC */

u32 D_L01_001F70B4[1] = {
#include "data_inc/D_L01_001F70B4.inc"
};

u32 D_L01_001F70B8[1] = {
#include "data_inc/D_L01_001F70B8.inc"
};

u32 D_L01_001F70BC[1] = {
#include "data_inc/D_L01_001F70BC.inc"
};

u32 D_L01_001F70C0[1] = {
#include "data_inc/D_L01_001F70C0.inc"
};

u32 D_L01_001F70C4[2] = {0}; /* D_L01_001F70C4 */

u32 D_L01_001F70CC[1] = {
#include "data_inc/D_L01_001F70CC.inc"
};

u32 D_L01_001F70D0[1] = {
#include "data_inc/D_L01_001F70D0.inc"
};

u32 D_L01_001F70D4[1] = {0}; /* D_L01_001F70D4 */

u32 D_L01_001F70D8[1] = {
#include "data_inc/D_L01_001F70D8.inc"
};

u32 D_L01_001F70DC[35] = {0}; /* D_L01_001F70DC */

u32 D_L01_001F7174[1] = {0}; /* D_L01_001F7174 */

u8 D_L01_001F7179[3] = {0}; /* D_L01_001F7179 */

/* Horizontal offset added to the mapped point */
f32 map_view_offset_x[1] = {
#include "data_inc/D_L01_001F7188.inc"
};

/* Vertical offset added to the mapped point */
f32 map_view_offset_y[1] = {
#include "data_inc/D_L01_001F718C.inc"
};

/* Leading byte enables both map coordinate offsets */
u8 map_view_offset_enabled[] = {
#include "data_inc/D_L01_001F7190.inc"
};

u32 D_L01_001F71CC[1] = {0}; /* D_L01_001F71CC */

u32 D_L01_001FB380[404] = {0}; /* D_L01_001FB380 */

/* Texture whose width is saved during picker setup. */
s32 picker_texture_handle[1] = {0}; /* D_L01_001FBA88 */

u32 D_L01_001FBA8C[61] = {0}; /* D_L01_001FBA8C */

u32 D_L01_001FBB80[148] = {0}; /* D_L01_001FBB80 */

u16 D_L01_001FBDE6[1] = {0}; /* D_L01_001FBDE6 */

u8 D_L01_001FBDF5[1] = {0}; /* D_L01_001FBDF5 */

u8 D_L01_001FBDF7[1] = {0}; /* D_L01_001FBDF7 */

u8 D_L01_001FBE09[3] = {0}; /* D_L01_001FBE09 */

u8 D_L01_001FBE11[7] = {0}; /* D_L01_001FBE11 */

u8 D_L01_001FBFD1[3] = {0}; /* D_L01_001FBFD1 */

/* Index clamped to the available item range by debug input. */
s32 hud_debug_item[1] = {0}; /* D_L01_001FBFD4 */

/* Color toggled by debug input. */
u32 hud_debug_color[1] = {
#include "data_inc/D_L01_001FBFD8.inc"
};

/* Set after requesting a test texture and cleared before reloading HUD assets. */
u8 hud_reload_pending[1] = {0}; /* D_L01_001FBFDC */

/* Selects the test texture instead of the character grid. */
u8 hud_debug_show_texture[1] = {0}; /* D_L01_001FBFDD */

u16 D_L01_001FBFDE[1] = {0}; /* D_L01_001FBFDE */

/* Texture handle used for the test rectangle. */
s32 hud_debug_texture[1] = {0}; /* D_L01_001FBFE0 */

u32 D_L01_001FBFE4[3] = {0}; /* D_L01_001FBFE4 */

/* Projection selected in mode three for the first aspect ratio. */
Matrix hud_projection_mode_three_primary[1] = {
#include "data_inc/D_L01_001FC070.inc"
};

/* Projection selected in mode three for the alternate aspect ratio. */
Matrix hud_projection_mode_three_alternate[1] = {
#include "data_inc/D_L01_001FC0B0.inc"
};

u8 D_L01_001FC0F9[7] = {0}; /* D_L01_001FC0F9 */

u32 D_L01_001FC10C[1] = {0}; /* D_L01_001FC10C */

u8 D_L01_001FC113[1] = {0}; /* D_L01_001FC113 */

/* Single character copied before the text terminator */
u8 hud_debug_character[1] = {
#include "data_inc/D_L01_001FC118.inc"
};

u8 D_L01_001FC119[3] = {0}; /* D_L01_001FC119 */

/* Text identifier looked up for the test panel */
s32 hud_debug_text_id[1] = {0}; /* D_L01_001FC11C */

/* Enables additional test panel setup */
u8 D_L01_001FC120[1] = {0}; /* D_L01_001FC120 */

u8 D_L01_001FC121[3] = {0}; /* D_L01_001FC121 */

/* Number of characters drawn on each test row */
u32 hud_glyph_columns[1] = {
#include "data_inc/D_L01_001FC124.inc"
};

/* Enables a prefix before each test character */
u8 hud_glyph_prefix_enabled[1] = {0}; /* D_L01_001FC128 */

u8 D_L01_001FC129[3] = {0}; /* D_L01_001FC129 */

/* Common horizontal and vertical glyph scale */
f32 hud_glyph_scale[1] = {
#include "data_inc/D_L01_001FC12C.inc"
};

u8 D_L01_001FC159[3] = {0}; /* D_L01_001FC159 */

u32 D_L01_001FC16C[1] = {0}; /* D_L01_001FC16C */

/* Address selected with the gauge blend factor */
f32 D_L01_001FC1A8[1] = {0}; /* D_L01_001FC1A8 */

u32 D_L01_001FC1D4[1] = {0}; /* D_L01_001FC1D4 */

u8 D_L01_001FC259[3] = {0}; /* D_L01_001FC259 */

/* Values passed to the indexed setup routine */
s32 D_L01_001FC270[5] = {
#include "data_inc/D_L01_001FC270.inc"
};

/* First word selects an overlay drawing case */
s32 D_L01_001FC28C[8] = {
#include "data_inc/D_L01_001FC28C.inc"
};

/* First word selects the slot setup case */
s32 D_L01_001FC2AC[3] = {
#include "data_inc/D_L01_001FC2AC.inc"
};

u32 D_L01_001FC30C[1] = {0}; /* D_L01_001FC30C */

/* Stores the presentation result for each slot */
s32 D_L01_001FC320[15] = {
#include "data_inc/D_L01_001FC320.inc"
};

/* First color receives the new alpha before drawing a rectangle */
u32 D_L01_001FC35C[2] = {
#include "data_inc/D_L01_001FC35C.inc"
};

u32 D_L01_001FC36C[1] = {0}; /* D_L01_001FC36C */

/* Selects a bank of HUD offsets */
u32 hud_offset_bank[1] = {0}; /* D_L01_001FC370 */

u32 D_L01_001FC374[1] = {0}; /* D_L01_001FC374 */

/* Base of the indexed HUD offset lookup */
u32 hud_offset_data[2] = {0}; /* D_L01_001FC378 */

u32 D_L01_001FC380[182] = {
#include "data_inc/D_L01_001FC380.inc"
};

/* First short table initialized for an overlay slot */
s16 D_L01_001FC658[4] = {
#include "data_inc/D_L01_001FC658.inc"
};

/* Second short table initialized for an overlay slot */
s16 D_L01_001FC660[4] = {
#include "data_inc/D_L01_001FC660.inc"
};

u32 D_L01_001FC6CC[1] = {0}; /* D_L01_001FC6CC */

u32 D_L01_001FC714[1] = {0}; /* D_L01_001FC714 */

/* Number formatted by the progress panel */
s32 progress_panel_number[2] = {0}; /* D_L01_001FC7C8 */

/* Clears the display override on expiry */
s32 weapon_display_timer[2] = {0}; /* D_L01_001FC7D0 */

/* Last name pointer compared for each slot */
s32 message_panel_name[3] = {
#include "data_inc/D_L01_001FC9E8.inc"
};

/* Flag cleared by setup and returned by the status query */
u8 D_L01_001FCA04[1] = {0}; /* D_L01_001FCA04 */

u16 D_L01_001FCA06[1] = {0}; /* D_L01_001FCA06 */

u8 D_L01_001FCA24[SIZE_D_L01_001FCA24] = {0}; /* D_L01_001FCA24 */

/* Countdown reloaded at each phase change */
u8 menu_blink_timer[1] = {0}; /* D_L01_001FCA25 */

/* Reload value for the blink timer */
u8 menu_blink_period[1] = {
#include "data_inc/D_L01_001FCA26.inc"
};

u8 D_L01_001FCA27[1] = {0}; /* D_L01_001FCA27 */

u32 D_L01_001FCA28[] = {
#include "data_inc/D_L01_001FCA28.inc"
};

u32 D_L01_001FCA2C[] = {
#include "data_inc/D_L01_001FCA2C.inc"
};

/* Cleared by the multiplayer pause input handler */
u8 D_L01_001FCA84[1] = {
#include "data_inc/D_L01_001FCA84.inc"
};

u8 D_L01_001FCA85[3] = {0}; /* D_L01_001FCA85 */

u8 D_L01_001FCA8D[3] = {0}; /* D_L01_001FCA8D */

/* Menu countdown decremented while nonzero */
u32 D_L01_001FCA90[1] = {0}; /* D_L01_001FCA90 */

u32 D_L01_001FCA94[1] = {0}; /* D_L01_001FCA94 */

/* First byte receives the low byte of the argument */
u8 D_L01_001FCA98[12] = {
#include "data_inc/D_L01_001FCA98.inc"
};

u32 D_L01_001FCAFC[1] = {0}; /* D_L01_001FCAFC */

u8 D_L01_001FCB29[3] = {0}; /* D_L01_001FCB29 */

u8 D_L01_001FDB65[3] = {0}; /* D_L01_001FDB65 */

u32 D_L01_001FDB6C[1] = {0}; /* D_L01_001FDB6C */

u32 D_L01_001FDB70[58] = {
#include "data_inc/D_L01_001FDB70.inc"
};

u32 D_L01_001FDC58[58] = {
#include "data_inc/D_L01_001FDC58.inc"
};

u32 D_L01_001FDD40[58] = {
#include "data_inc/D_L01_001FDD40.inc"
};

u32 D_L01_001FDE28[58] = {
#include "data_inc/D_L01_001FDE28.inc"
};

u32 D_L01_001FDF10[58] = {
#include "data_inc/D_L01_001FDF10.inc"
};

u32 D_L01_001FDFF8[58] = {
#include "data_inc/D_L01_001FDFF8.inc"
};

u32 D_L01_001FE0E0[58] = {
#include "data_inc/D_L01_001FE0E0.inc"
};

u32 D_L01_001FE1C8[58] = {
#include "data_inc/D_L01_001FE1C8.inc"
};

u32 D_L01_001FE2B0[1] = {
#include "data_inc/D_L01_001FE2B0.inc"
};

u32 D_L01_001FE2B4[1] = {
#include "data_inc/D_L01_001FE2B4.inc"
};

u32 D_L01_001FE2B8[1] = {
#include "data_inc/D_L01_001FE2B8.inc"
};

u32 D_L01_001FE2BC[1] = {
#include "data_inc/D_L01_001FE2BC.inc"
};

u32 D_L01_001FE2C0[1] = {
#include "data_inc/D_L01_001FE2C0.inc"
};

u32 D_L01_001FE2C4[1] = {
#include "data_inc/D_L01_001FE2C4.inc"
};

u32 D_L01_001FE2C8[1] = {
#include "data_inc/D_L01_001FE2C8.inc"
};

u32 D_L01_001FE2CC[1] = {
#include "data_inc/D_L01_001FE2CC.inc"
};

u32 D_L01_001FE2D0[2] = {0}; /* D_L01_001FE2D0 */

u32 D_L01_001FE2DC[41] = {
#include "data_inc/D_L01_001FE2DC.inc"
};

u16 D_L01_001FE386[1] = {0}; /* D_L01_001FE386 */

u8 D_L01_001FE39D[3] = {0}; /* D_L01_001FE39D */

u32 D_L01_001FE3A8[58] = {
#include "data_inc/D_L01_001FE3A8.inc"
};

u32 D_L01_001FE490[58] = {
#include "data_inc/D_L01_001FE490.inc"
};

u32 D_L01_001FE578[58] = {
#include "data_inc/D_L01_001FE578.inc"
};

u32 D_L01_001FE660[58] = {
#include "data_inc/D_L01_001FE660.inc"
};

u32 D_L01_001FE748[58] = {
#include "data_inc/D_L01_001FE748.inc"
};

u32 D_L01_001FE830[58] = {
#include "data_inc/D_L01_001FE830.inc"
};

u32 D_L01_001FE918[58] = {
#include "data_inc/D_L01_001FE918.inc"
};

u32 D_L01_001FEA00[1] = {
#include "data_inc/D_L01_001FEA00.inc"
};

u32 D_L01_001FEA04[1] = {
#include "data_inc/D_L01_001FEA04.inc"
};

u32 D_L01_001FEA08[1] = {
#include "data_inc/D_L01_001FEA08.inc"
};

u32 D_L01_001FEA0C[1] = {
#include "data_inc/D_L01_001FEA0C.inc"
};

u32 D_L01_001FEA10[1] = {
#include "data_inc/D_L01_001FEA10.inc"
};

u32 D_L01_001FEA14[1] = {
#include "data_inc/D_L01_001FEA14.inc"
};

u32 D_L01_001FEA18[1] = {
#include "data_inc/D_L01_001FEA18.inc"
};

u32 D_L01_001FEA1C[1] = {0}; /* D_L01_001FEA1C */

u32 D_L01_001FEA24[41] = {
#include "data_inc/D_L01_001FEA24.inc"
};

u32 D_L01_001FEACC[1] = {0}; /* D_L01_001FEACC */

u8 D_L01_001FEAE5[3] = {0}; /* D_L01_001FEAE5 */

u32 D_L01_001FEAE8[58] = {
#include "data_inc/D_L01_001FEAE8.inc"
};

u32 D_L01_001FEBD0[58] = {
#include "data_inc/D_L01_001FEBD0.inc"
};

u32 D_L01_001FECB8[1] = {
#include "data_inc/D_L01_001FECB8.inc"
};

u32 D_L01_001FECBC[1] = {
#include "data_inc/D_L01_001FECBC.inc"
};

u32 D_L01_001FECC0[2] = {0}; /* D_L01_001FECC0 */

u32 D_L01_001FECE8[52] = {
#include "data_inc/D_L01_001FECE8.inc"
};

/* Compared with the selected entry before model lookup */
s32 D_L01_001FEE68[1] = {0}; /* D_L01_001FEE68 */

u8 D_L01_001FEE6D[3] = {0}; /* D_L01_001FEE6D */

/* Upper bound for column wraparound */
s32 quick_select_last_column[1] = {
#include "data_inc/D_L01_001FEE70.inc"
};

/* Upper bound for row wraparound */
s32 quick_select_last_row[1] = {
#include "data_inc/D_L01_001FEE74.inc"
};

u8 D_L01_001FEF19[3] = {0}; /* D_L01_001FEF19 */

u16 D_L01_001FEF3E[1] = {0}; /* D_L01_001FEF3E */

u16 D_L01_001FEF42[1] = {0}; /* D_L01_001FEF42 */

u16 D_L01_001FEF46[1] = {0}; /* D_L01_001FEF46 */

u16 D_L01_001FEF4A[1] = {0}; /* D_L01_001FEF4A */

u16 D_L01_001FEF4E[1] = {0}; /* D_L01_001FEF4E */

u16 D_L01_001FEF52[1] = {0}; /* D_L01_001FEF52 */

u16 D_L01_001FEF56[1] = {0}; /* D_L01_001FEF56 */

u16 D_L01_001FEF5A[1] = {0}; /* D_L01_001FEF5A */

u8 D_L01_001FF001[3] = {0}; /* D_L01_001FF001 */

/* Supplies storage for the panel listing available slots. */
u8 slot_panel_storage[4112] = {
#include "data_inc/D_L01_001FF008.inc"
};

u32 D_L01_00200018[58] = {
#include "data_inc/D_L01_00200018.inc"
};

u32 D_L01_00200100[58] = {
#include "data_inc/D_L01_00200100.inc"
};

u32 D_L01_002001E8[58] = {
#include "data_inc/D_L01_002001E8.inc"
};

u32 D_L01_002002D0[1] = {
#include "data_inc/D_L01_002002D0.inc"
};

u32 D_L01_002002D4[1] = {
#include "data_inc/D_L01_002002D4.inc"
};

u32 D_L01_002002D8[1] = {
#include "data_inc/D_L01_002002D8.inc"
};

u32 D_L01_002002DC[1] = {0}; /* D_L01_002002DC */

/* The input handler checks the current item and stores the menu result. */
MenuInputState D_L01_002002E0[1] = {
#include "data_inc/D_L01_002002E0.inc"
};

u32 D_L01_00200300[35] = {
#include "data_inc/D_L01_00200300.inc"
};

/* Holds the buffer address passed to panel setup. */
u32 D_L01_0020038C[1] = {0}; /* D_L01_0020038C */

/* Stores the allocation passed to panel setup. */
u32 D_L01_0020039C[1] = {0}; /* D_L01_0020039C */

u8 D_L01_002003AD[3] = {0}; /* D_L01_002003AD */

/* Called with the playback context when present. */
u32 secondary_movie_completion[1] = {0}; /* D_L01_002003B0 */

/* Saved and restored around movie playback. */
s32 D_L01_002003B4[1] = {
#include "data_inc/D_L01_002003B4.inc"
};

/* Saved and restored around movie playback. */
s32 D_L01_002003B8[1] = {
#include "data_inc/D_L01_002003B8.inc"
};

/* Copies a playback flag when saving the movie state. */
u8 D_L01_002003BC[1] = {0}; /* D_L01_002003BC */

/* Supplies the first option after the movie path. */
u8 D_L01_002003BD[1] = {0}; /* D_L01_002003BD */

u16 D_L01_002003BE[1] = {0}; /* D_L01_002003BE */

/* Saved callback passed back to movie playback. */
u32 secondary_movie_saved_callback[1] = {0}; /* D_L01_002003C0 */

/* Saved context supplied to movie playback. */
u32 secondary_movie_saved_context[1] = {0}; /* D_L01_002003C4 */

/* Supplies the integer option following the movie context. */
s32 D_L01_002003C8[1] = {
#include "data_inc/D_L01_002003C8.inc"
};

/* Supplies the last option to movie playback. */
u8 D_L01_002003CC[20] = {
#include "data_inc/D_L01_002003CC.inc"
};

/* Multiplayer code toggles the enable byte within the full entry. */
u8 D_L01_002003E0[] = {
#include "data_inc/D_L01_002003E0.inc"
};

/* The menu toggles the leading enable byte with related entries. */
u8 D_L01_002004AC[28] = {
#include "data_inc/D_L01_002004AC.inc"
};

/* Multiplayer code toggles the enable byte within the full entry. */
u8 D_L01_002004C8[] = {
#include "data_inc/D_L01_002004C8.inc"
};

/* The menu toggles the leading enable byte with related entries. */
u8 D_L01_00200594[28] = {
#include "data_inc/D_L01_00200594.inc"
};

u32 D_L01_002005B0[51] = {
#include "data_inc/D_L01_002005B0.inc"
};

/* The menu sets the leading byte from a separate state test. */
u8 D_L01_0020067C[28] = {
#include "data_inc/D_L01_0020067C.inc"
};

/* Multiplayer code toggles the enable byte within the full entry. */
u8 D_L01_00200698[] = {
#include "data_inc/D_L01_00200698.inc"
};

/* The menu toggles the leading enable byte with related entries. */
u8 D_L01_00200764[28] = {
#include "data_inc/D_L01_00200764.inc"
};

/* Multiplayer code toggles the enable byte within the full entry. */
u8 D_L01_00200780[] = {
#include "data_inc/D_L01_00200780.inc"
};

/* The menu toggles the leading enable byte with related entries. */
u8 D_L01_0020084C[28] = {
#include "data_inc/D_L01_0020084C.inc"
};

u32 D_L01_00200868[58] = {
#include "data_inc/D_L01_00200868.inc"
};

u32 D_L01_00200A38[1] = {
#include "data_inc/D_L01_00200A38.inc"
};

u32 D_L01_00200A3C[1] = {
#include "data_inc/D_L01_00200A3C.inc"
};

u32 D_L01_00200A40[1] = {
#include "data_inc/D_L01_00200A40.inc"
};

u32 D_L01_00200A44[1] = {
#include "data_inc/D_L01_00200A44.inc"
};

u32 D_L01_00200A48[1] = {
#include "data_inc/D_L01_00200A48.inc"
};

u32 D_L01_00200A4C[1] = {
#include "data_inc/D_L01_00200A4C.inc"
};

u32 D_L01_00200A50[1] = {
#include "data_inc/D_L01_00200A50.inc"
};

u32 D_L01_00200A54[1] = {0}; /* D_L01_00200A54 */

/* The input handler checks the current item and stores the menu result. */
MenuInputState D_L01_00200A58[1] = {
#include "data_inc/D_L01_00200A58.inc"
};

u32 D_L01_00200A78[35] = {
#include "data_inc/D_L01_00200A78.inc"
};

/* Menu buttons cycle the selection between two entries. */
s32 D_L01_00200B08[1] = {
#include "data_inc/D_L01_00200B08.inc"
};

u8 D_L01_00200B15[3] = {0}; /* D_L01_00200B15 */

/* Subtracted from both horizontal bounds. */
s32 D_L01_00200B24[1] = {
#include "data_inc/D_L01_00200B24.inc"
};

/* Updated before passing its color to the map texture call. */
MenuColorBlend map_texture_blend[1] = {
#include "data_inc/D_L01_00200B50.inc"
};

/* Added or subtracted on zoom input. */
f32 map_zoom_step[1] = {
#include "data_inc/D_L01_00200B7C.inc"
};

/* Upper limit on zoom. */
f32 map_zoom_max[1] = {
#include "data_inc/D_L01_00200B80.inc"
};

/* Lower limit on zoom. */
f32 map_zoom_min[1] = {
#include "data_inc/D_L01_00200B84.inc"
};

u16 D_L01_00200B92[1] = {0}; /* D_L01_00200B92 */

/* The leading scale converts both stick axes to integer offsets. */
MapPanSettings map_pan_settings[1] = {
#include "data_inc/D_L01_00200B94.inc"
};

/* Cleared during save menu reset. */
s32 D_L01_00200BA4[1] = {0}; /* D_L01_00200BA4 */

/* Cleared during save menu reset. */
s32 D_L01_00200BA8[1] = {0}; /* D_L01_00200BA8 */

/* Released and cleared when present. */
s32 save_menu_pending_handle[1] = {0}; /* D_L01_00200BAC */

/* Selects the exit callback after the first answer is chosen. */
u8 save_menu_confirmed[1] = {0}; /* D_L01_00200BB1 */

/* Passed to the memory card header mode setter. */
u8 save_header_only[1] = {0}; /* D_L01_00200BB2 */

u8 D_L01_00200BB3[1] = {0}; /* D_L01_00200BB3 */

/* Cleared during save menu cleanup. */
s32 D_L01_00200BB4[1] = {0}; /* D_L01_00200BB4 */

/* Cleared during save menu cleanup. */
s32 D_L01_00200BB8[1] = {0}; /* D_L01_00200BB8 */
