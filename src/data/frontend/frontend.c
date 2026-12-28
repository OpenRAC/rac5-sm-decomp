/* Address of the extra text drawn twice with a shadow. */
u32 title_movie_overlay_text[1] = {0}; /* D_FE_00027D10 */

u32 D_FE_00027D14[1] = {0}; /* D_FE_00027D14 */

/* Animation buffer usage sampled during a front end frame. */
s32 frontend_anim_buffer_used[1] = {0}; /* D_FE_00027E2C */

/* Set at the start of the front end update. */
u8 frontend_frame_start_flag[1] = {
#include "data_inc/D_FE_00027E43.inc"
};

/* Cleared each frame and set by the front end update. */
u8 frontend_frame_updated[1] = {0}; /* D_FE_00027E44 */

/* Selects the fixed matrix instead of the camera for sound updates. */
u8 frontend_sound_matrix_override[1] = {0}; /* D_FE_00027E45 */

u16 D_FE_00027E46[1] = {0}; /* D_FE_00027E46 */

/* Counts down before dispatching the pending request. */
s32 frontend_request_delay[1] = {0}; /* D_FE_00027E48 */

/* Triggers a mode request after the delay. */
s32 frontend_request_pending[1] = {0}; /* D_FE_00027E4C */

u8 D_FE_00027E51[3] = {0}; /* D_FE_00027E51 */

/* Cleared alongside the following word. */
u32 frontend_mode_change_delay[1] = {0}; /* D_FE_00027E74 */

/* First word cleared alongside the preceding word. */
u32 frontend_sound_test_argument[3] = {
#include "data_inc/D_FE_00027E78.inc"
};

/* Numeric argument saved for the im launch option. */
s32 launch_im_value[1] = {0}; /* D_FE_00027E84 */

/* Numeric argument saved for the ig launch option. */
s32 launch_ig_value[1] = {0}; /* D_FE_00027E88 */

/* Mailbox used for blocking receive and polling. */
s32 mailbox_receive_id[1] = {0}; /* D_FE_00027E8C */

/* Numeric argument set from the command line or a mailbox message. */
s32 launch_ot_value[1] = {0}; /* D_FE_00027E90 */

u16 D_FE_0002AD0A[3] = {0}; /* D_FE_0002AD0A */

/* Suppresses the pending controller callback. */
u8 controller_callback_blocked[1] = {0}; /* D_FE_0002AD20 */

u8 D_FE_0002AD21[3] = {0}; /* D_FE_0002AD21 */

/* First word holds the callback address for a port and slot. */
u32 controller_port_callback[7] = {
#include "data_inc/D_FE_0002AD24.inc"
};

u32 D_FE_0002AFCC[1] = {0}; /* D_FE_0002AFCC */

/* Matrix copied into the matrix stack during setup. */
Matrix matrix_stack_initial_value[1] = {
#include "data_inc/D_FE_0002AFD0.inc"
};

u32 D_FE_0002B174[1] = {0}; /* D_FE_0002B174 */

u32 D_FE_0002B178[1] = {
#include "data_inc/D_FE_0002B178.inc"
};

/* First byte enables waiting for vertical blank on swap. */
u8 vram_wait_for_vblank[4] = {
#include "data_inc/D_FE_0002B17C.inc"
};

/* First word records the blank counter at the previous swap. */
s32 vram_last_vblank[5] = {
#include "data_inc/D_FE_0002B180.inc"
};

u8 D_FE_0002FDF5[3] = {0}; /* D_FE_0002FDF5 */

/* Handle used for the left half of the panel. */
s32 frontend_left_panel_texture[1] = {0}; /* D_FE_0002FDF8 */

/* Handle used for the right half of the panel. */
s32 frontend_right_panel_texture[1] = {0}; /* D_FE_0002FDFC */

u8 D_FE_0002FE00[1] = {0}; /* D_FE_0002FE00 */

u16 D_FE_0002FE02[3] = {0}; /* D_FE_0002FE02 */

/* Addresses of the font assets passed to texture registration. */
u32 frontend_font_sources[2] = {0}; /* D_FE_0002FE08 */

/* Address of packed icon data used to enumerate textures. */
u32 frontend_packed_icons[1] = {0}; /* D_FE_0002FE10 */

u32 D_FE_0003011C[1] = {0}; /* D_FE_0003011C */

u8 D_FE_00030120[1] = {0}; /* D_FE_00030120 */

u8 D_FE_00030121[1] = {0}; /* D_FE_00030121 */

u8 D_FE_00030122[1] = {0}; /* D_FE_00030122 */

u8 D_FE_00030123[1] = {0}; /* D_FE_00030123 */

u32 D_FE_00030124[1] = {0}; /* D_FE_00030124 */

u8 D_FE_00030128[1] = {
#include "data_inc/D_FE_00030128.inc"
};

u8 D_FE_00030129[3] = {0}; /* D_FE_00030129 */

u32 D_FE_0003012C[1] = {0}; /* D_FE_0003012C */

u8 D_FE_00030130[1] = {0}; /* D_FE_00030130 */

u8 D_FE_00030131[3] = {0}; /* D_FE_00030131 */

u32 D_FE_00030134[1] = {
#include "data_inc/D_FE_00030134.inc"
};

u8 D_FE_00030138[1] = {0}; /* D_FE_00030138 */

u8 D_FE_00030139[3] = {0}; /* D_FE_00030139 */

u32 D_FE_0003013C[1] = {
#include "data_inc/D_FE_0003013C.inc"
};

char D_FE_00030140[4] = {
#include "data_inc/D_FE_00030140.inc"
};

u32 D_FE_00030144[1] = {0}; /* D_FE_00030144 */

u32 D_FE_00030148[1] = {
#include "data_inc/D_FE_00030148.inc"
};

u32 D_FE_0003014C[1] = {
#include "data_inc/D_FE_0003014C.inc"
};

u32 D_FE_00030150[1] = {
#include "data_inc/D_FE_00030150.inc"
};

u32 D_FE_00030154[1] = {
#include "data_inc/D_FE_00030154.inc"
};

u32 D_FE_00030158[1] = {0}; /* D_FE_00030158 */

u8 D_FE_0003015C[1] = {0}; /* D_FE_0003015C */

u8 D_FE_0003015D[1] = {
#include "data_inc/D_FE_0003015D.inc"
};

/* Skips clearing and loading the packed icons when set. */
u8 frontend_skip_icon_load[1] = {0}; /* D_FE_0003015E */

/* First byte prevents repeating font texture setup. */
u8 frontend_font_load_started[9] = {
#include "data_inc/D_FE_0003015F.inc"
};

u8 D_FE_00030261[3] = {0}; /* D_FE_00030261 */

u8 D_FE_00030269[3] = {0}; /* D_FE_00030269 */

/* Key checked before looking up message text again. */
s32 message_cached_key[1] = {0}; /* D_FE_00030418 */

/* First word caches the text address for the last key. */
u32 message_cached_text[2] = {
#include "data_inc/D_FE_0003041C.inc"
};

u32 D_FE_00030434[1] = {0}; /* D_FE_00030434 */

u32 D_FE_00030450[1] = {0}; /* D_FE_00030450 */

u8 D_FE_00030455[3] = {0}; /* D_FE_00030455 */

u8 D_FE_00030491[3] = {0}; /* D_FE_00030491 */

/* Current state of the startup and menu dispatcher. */
s32 frontend_state[1] = {
#include "data_inc/D_FE_00030574.inc"
};

/* State entered by the continuation step. */
s32 frontend_queued_state[1] = {
#include "data_inc/D_FE_00030578.inc"
};

/* State entered when the fade to black finishes. */
s32 frontend_after_fade_state[1] = {
#include "data_inc/D_FE_0003057C.inc"
};

/* Selects which menu to draw during a fade. */
s32 frontend_fade_draw_state[1] = {0}; /* D_FE_00030580 */

u8 D_FE_00030585[3] = {0}; /* D_FE_00030585 */

u32 D_FE_000305B4[1] = {0}; /* D_FE_000305B4 */

/* Color animation sampled for the main menu each frame. */
UiColorFade frontend_primary_fade[1] = {
#include "data_inc/D_FE_000305B8.inc"
};

/* Second color animation advanced by the front end. */
UiColorFade frontend_secondary_fade[1] = {
#include "data_inc/D_FE_000305E0.inc"
};

/* Third color animation advanced by the front end. */
UiColorFade frontend_third_fade[1] = {
#include "data_inc/D_FE_00030608.inc"
};

u8 D_FE_00030A99[3] = {0}; /* D_FE_00030A99 */

/* First word records the state compared at the next update. */
s32 frontend_previous_state[3] = {
#include "data_inc/D_FE_00030A9C.inc"
};

u32 D_FE_00032520[2] = {0}; /* D_FE_00032520 */

u32 D_FE_000325FC[1] = {0}; /* D_FE_000325FC */

u32 D_FE_00032600[1] = {0}; /* D_FE_00032600 */

u32 D_FE_00032604[1] = {0}; /* D_FE_00032604 */

u16 D_FE_0003272A[3] = {0}; /* D_FE_0003272A */

u8 D_FE_0003273B[17] = {
#include "data_inc/D_FE_0003273B.inc"
};

/* Description keys indexed by level number. */
s32 level_description_keys[12] = {
#include "data_inc/D_FE_00032780.inc"
};

/* Packed texture source for the left panel. */
u32 frontend_left_panel_data[] = {
#include "data_inc/D_FE_00032880.inc"
};

/* Packed texture source for the right panel. */
u32 frontend_right_panel_data[] = {
#include "data_inc/D_FE_00076980.inc"
};

u32 D_FE_000BAA80[76447] = {
#include "data_inc/D_FE_000BAA80.inc"
};

u32 D_FE_00106824[1] = {
#include "data_inc/D_FE_00106824.inc"
};

u32 D_FE_00106828[1] = {
#include "data_inc/D_FE_00106828.inc"
};

u32 D_FE_0010682C[1] = {
#include "data_inc/D_FE_0010682C.inc"
};

u32 D_FE_00106830[1] = {
#include "data_inc/D_FE_00106830.inc"
};

char D_FE_00106834[212] = {
#include "data_inc/D_FE_00106834.inc"
};

u32 D_FE_0010693C[1] = {0}; /* D_FE_0010693C */

char D_FE_001069AA[150] = {
#include "data_inc/D_FE_001069AA.inc"
};

u32 D_FE_00106A40[15] = {
#include "data_inc/D_FE_00106A40.inc"
};

u32 D_FE_00106A7C[1] = {0}; /* D_FE_00106A7C */

u32 D_FE_00106A80[15] = {
#include "data_inc/D_FE_00106A80.inc"
};

u32 D_FE_00106ABC[1] = {0}; /* D_FE_00106ABC */

u32 D_FE_00106AC0[15] = {
#include "data_inc/D_FE_00106AC0.inc"
};

u32 D_FE_00106AFC[59] = {
#include "data_inc/D_FE_00106AFC.inc"
};

u8 D_FE_00106BEB[5] = {0}; /* D_FE_00106BEB */

u32 D_FE_00106BF4[3] = {0}; /* D_FE_00106BF4 */

u32 D_FE_00106C00[21] = {
#include "data_inc/D_FE_00106C00.inc"
};

char D_FE_00106C54[132] = {
#include "data_inc/D_FE_00106C54.inc"
};

u16 D_FE_00106D5A[163] = {
#include "data_inc/D_FE_00106D5A.inc"
};

u8 D_FE_00106EA7[209] = {
#include "data_inc/D_FE_00106EA7.inc"
};

char D_FE_001070CB[1237] = {
#include "data_inc/D_FE_001070CB.inc"
};

char D_FE_001075C2[446] = {
#include "data_inc/D_FE_001075C2.inc"
};

u32 D_FE_0010798C[1] = {0}; /* D_FE_0010798C */

char D_FE_001079D0[384] = {
#include "data_inc/D_FE_001079D0.inc"
};

u32 D_FE_00107B70[7] = {
#include "data_inc/D_FE_00107B70.inc"
};

char D_FE_00107B8C[124] = {
#include "data_inc/D_FE_00107B8C.inc"
};

char D_FE_00107CEE[402] = {
#include "data_inc/D_FE_00107CEE.inc"
};

/* Jump table of a switch in GetBufferIndex. */
u32 switch_get_buffer_index[10] = {
#include "data_inc/D_FE_00107E80.inc"
};

char D_FE_00107EC0[416] = {
#include "data_inc/D_FE_00107EC0.inc"
};

u16 D_FE_00108A66[1] = {0}; /* D_FE_00108A66 */

/* Label passed at the start of frontend initialization. */
char frontend_startup_label[10] = {
#include "data_inc/D_FE_00108A68.inc"
};

u16 D_FE_00108A72[3] = {0}; /* D_FE_00108A72 */

/* The reel selector returns this string address regardless of its argument. */
char frontend_reel_selector_name[8] = {
#include "data_inc/D_FE_00108A78.inc"
};

/* Returned by the attract name accessor. */
char frontend_attract_name[8] = {
#include "data_inc/D_FE_00108A80.inc"
};

u32 D_FE_00108C70[47] = {
#include "data_inc/D_FE_00108C70.inc"
};

char D_FE_00108D2C[276] = {
#include "data_inc/D_FE_00108D2C.inc"
};

u8 D_FE_00108F59[7] = {0}; /* D_FE_00108F59 */

/* Scene setup copies eight halfwords and passes alternate ones as rectangle coordinates. */
s16 frontend_scene_rect[80] = {
#include "data_inc/D_FE_00108F60.inc"
};

u32 D_FE_00109698[2] = {0}; /* D_FE_00109698 */

char D_FE_0010992A[126] = {
#include "data_inc/D_FE_0010992A.inc"
};

char D_FE_00109AD8[144] = {
#include "data_inc/D_FE_00109AD8.inc"
};

/* Jump table of a switch in GetLevelNameEntry. */
u32 switch_get_level_name_entry[10] = {
#include "data_inc/D_FE_00109B70.inc"
};

u32 D_FE_00109B98[2] = {0}; /* D_FE_00109B98 */

u32 D_FE_00109BA0[10] = {
#include "data_inc/D_FE_00109BA0.inc"
};

/* File passed to the frontend localization loader. */
char frontend_localization_path[25] = {
#include "data_inc/D_FE_00109BC8.inc"
};

u8 D_FE_00109BE1[7] = {0}; /* D_FE_00109BE1 */

char D_FE_00109DFC[428] = {
#include "data_inc/D_FE_00109DFC.inc"
};

u16 D_FE_0010A13A[3] = {0}; /* D_FE_0010A13A */

u8 D_PAL_FE_00030F1D[3] = {0}; /* D_PAL_FE_00030F1D */

u32 D_PAL_FE_000310EC[1] = {0}; /* D_PAL_FE_000310EC */

u8 D_PAL_FE_00031210[1] = {0}; /* D_PAL_FE_00031210 */

u8 D_PAL_FE_00031211[1] = {0}; /* D_PAL_FE_00031211 */

u8 D_PAL_FE_00031212[1] = {0}; /* D_PAL_FE_00031212 */

u8 D_PAL_FE_00031213[1] = {0}; /* D_PAL_FE_00031213 */

u32 D_PAL_FE_00031214[1] = {0}; /* D_PAL_FE_00031214 */

u8 D_PAL_FE_00031218[1] = {
#include "data_inc/D_PAL_FE_00031218.inc"
};

u8 D_PAL_FE_00031219[3] = {0}; /* D_PAL_FE_00031219 */

u32 D_PAL_FE_0003121C[1] = {0}; /* D_PAL_FE_0003121C */

u8 D_PAL_FE_00031220[1] = {0}; /* D_PAL_FE_00031220 */

u8 D_PAL_FE_00031221[3] = {0}; /* D_PAL_FE_00031221 */

u32 D_PAL_FE_00031224[1] = {
#include "data_inc/D_PAL_FE_00031224.inc"
};

u8 D_PAL_FE_00031228[1] = {0}; /* D_PAL_FE_00031228 */

u8 D_PAL_FE_00031229[3] = {0}; /* D_PAL_FE_00031229 */

u32 D_PAL_FE_0003122C[1] = {
#include "data_inc/D_PAL_FE_0003122C.inc"
};

u32 D_PAL_FE_00031230[1] = {
#include "data_inc/D_PAL_FE_00031230.inc"
};

u32 D_PAL_FE_00031234[1] = {0}; /* D_PAL_FE_00031234 */

u32 D_PAL_FE_00031238[1] = {
#include "data_inc/D_PAL_FE_00031238.inc"
};

u32 D_PAL_FE_0003123C[1] = {
#include "data_inc/D_PAL_FE_0003123C.inc"
};

u32 D_PAL_FE_00031240[1] = {
#include "data_inc/D_PAL_FE_00031240.inc"
};

u32 D_PAL_FE_00031244[1] = {
#include "data_inc/D_PAL_FE_00031244.inc"
};

u32 D_PAL_FE_00031248[1] = {0}; /* D_PAL_FE_00031248 */

u8 D_PAL_FE_0003124C[1] = {0}; /* D_PAL_FE_0003124C */

u8 D_PAL_FE_0003124D[1] = {
#include "data_inc/D_PAL_FE_0003124D.inc"
};

/* Icon numbers indexed by menu row and column. */
s32 pal_language_icons[16] = {
#include "data_inc/D_PAL_FE_00031350.inc"
};

/* Language identifiers indexed by menu row and column. */
s32 pal_language_ids[16] = {
#include "data_inc/D_PAL_FE_00031390.inc"
};

/* Horizontal cursor position in the language menu. */
s32 pal_language_column[1] = {0}; /* D_PAL_FE_000313F8 */

/* Vertical cursor position in the language menu. */
s32 pal_language_row[1] = {0}; /* D_PAL_FE_000313FC */

/* First word counts down after cursor movement before applying a language change. */
s32 pal_language_delay[3] = {
#include "data_inc/D_PAL_FE_00031400.inc"
};

u32 D_PAL_FE_000317A4[1] = {0}; /* D_PAL_FE_000317A4 */

char D_PAL_FE_0003383B[13] = {
#include "data_inc/D_PAL_FE_0003383B.inc"
};

/* Text identifier indexed by language. */
s32 pal_language_labels[13] = {
#include "data_inc/D_PAL_FE_00033848.inc"
};

u32 D_PAL_FE_00070440[76448] = {
#include "data_inc/D_PAL_FE_00070440.inc"
};

/* Text passed with the archive during display asset setup. */
char pal_hud_asset_key[5] = {
#include "data_inc/D_PAL_FE_000BAEC0.inc"
};

u8 D_PAL_FE_000BAEC5[45211] = {
#include "data_inc/D_PAL_FE_000BAEC5.inc"
};

u32 D_PAL_FE_000C729C[1] = {
#include "data_inc/D_PAL_FE_000C729C.inc"
};

char D_PAL_FE_000C72A0[232] = {
#include "data_inc/D_PAL_FE_000C72A0.inc"
};

char D_PAL_FE_000C877E[530] = {
#include "data_inc/D_PAL_FE_000C877E.inc"
};

u8 D_PAL_FE_000C9621[7] = {0}; /* D_PAL_FE_000C9621 */
