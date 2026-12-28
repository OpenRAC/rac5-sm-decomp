/* Cleared by the multiplayer pause input handler */
u8 multiplayer_pause_done[1] = {
#include "data_inc/D_L01_001FCA84.inc"
};

/* Orthographic bounds passed in projection order. */
f32 multiplayer_preview_ortho[6] = {
#include "data_inc/D_L16_001AA370.inc"
};

/* Field of view passed to perspective setup. */
f32 multiplayer_preview_fov[1] = {
#include "data_inc/D_L16_001AA388.inc"
};

/* Aspect ratio passed to perspective setup. */
f32 multiplayer_preview_aspect[1] = {
#include "data_inc/D_L16_001AA38C.inc"
};

/* Near plane for the preview projection. */
f32 multiplayer_preview_near[1] = {
#include "data_inc/D_L16_001AA390.inc"
};

/* Far plane for the preview projection. */
f32 multiplayer_preview_far[1] = {
#include "data_inc/D_L16_001AA394.inc"
};

/* Eye position for the model preview. */
VectorSlot multiplayer_preview_eye[1] = {
#include "data_inc/D_L16_001AA398.inc"
};

/* Look target for the model preview. */
VectorSlot multiplayer_preview_target[1] = {
#include "data_inc/D_L16_001AA3A8.inc"
};

/* Entries passed to the mesh routine by player part. */
s32 multiplayer_preview_parts[6] = {0}; /* D_L16_001AA3B8 */

/* Enables the initial matrix push. */
u8 multiplayer_preview_push[1] = {0}; /* D_L16_001AA3D0 */

/* Selects orthographic projection after the matrix push. */
u8 multiplayer_preview_use_ortho[1] = {0}; /* D_L16_001AA3D1 */

/* Requests a matrix push if the initial push was skipped. */
u8 multiplayer_preview_extra_push[10] = {
#include "data_inc/D_L16_001AA3D2.inc"
};

MenuItem mp_input_menu_item_0[1] = {
#include "data_inc/D_L16_001AED70.inc"
};

MenuItem mp_input_menu_item_1[1] = {
#include "data_inc/D_L16_001AEE58.inc"
};

MenuItem mp_input_menu_item_2[1] = {
#include "data_inc/D_L16_001AEF40.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress multiplayer_menu_input_pointers[4] = {
#include "data_inc/D_L16_001AF028.inc"
};

/* The renderer reads the items and selection together with the scroll and cursor settings. */
PauseMenu multiplayer_menu_input[1] = {
#include "data_inc/D_L16_001AF038.inc"
};

/* Set and cleared by input index in quick select. */
u8 multiplayer_quick_select_flags[2] = {0}; /* D_L16_001AF4A0 */

/* Enables setting the quick select flag for the current input. */
u8 multiplayer_quick_select_enabled[1] = {
#include "data_inc/D_L16_001AF4A2.inc"
};

/* Icon identifiers shared by several menu captions. */
s32 mp_menu_icons[4] = {
#include "data_inc/D_L16_001B9238.inc"
};

/* Icon list passed with the localized caption. */
s32 mp_caption_icons[4] = {
#include "data_inc/D_L16_001B9248.inc"
};

/* Icon identifiers drawn on the unlock page. */
s32 mp_unlock_page_icons[4] = {
#include "data_inc/D_L16_001B92B8.inc"
};

/* Icon identifiers drawn with the match options. */
s32 mp_options_page_icons[4] = {
#include "data_inc/D_L16_001B92C8.inc"
};

/* Caption icons shared by two screens. */
s32 mp_meter_caption_icons[4] = {
#include "data_inc/D_L16_001B92D8.inc"
};

/* The multiplayer menu toggles this entry through its enable byte. */
MenuItem mp_first_toggle_item[1] = {
#include "data_inc/D_L16_001BA618.inc"
};

/* The multiplayer menu toggles this entry through its enable byte. */
MenuItem mp_second_toggle_item[1] = {
#include "data_inc/D_L16_001BA700.inc"
};

/* The multiplayer menu toggles this entry through its enable byte. */
MenuItem mp_third_toggle_item[1] = {
#include "data_inc/D_L16_001BA7E8.inc"
};

/* The cursor item includes the enabled flag and four display nodes. */
MenuItem mp_cursor_menu_item_0[1] = {
#include "data_inc/D_L16_001BA988.inc"
};

MenuItem mp_cursor_menu_item_1[1] = {
#include "data_inc/D_L16_001BAA70.inc"
};

MenuItem mp_cursor_menu_item_2[1] = {
#include "data_inc/D_L16_001BAB58.inc"
};

/* The menu cursor selects from these entry pointers. */
DataAddress mp_cursor_entries[3] = {
#include "data_inc/D_L16_001BAC40.inc"
};

u32 D_L16_001BAC4C[1] = {0}; /* D_L16_001BAC4C */

PauseMenu mp_profile_menu_cursor[1] = {
#include "data_inc/D_L16_001BAC50.inc"
};

MenuItem mp_stats_menu_item_0[1] = {
#include "data_inc/D_L16_001BB630.inc"
};

MenuItem mp_stats_menu_item_1[1] = {
#include "data_inc/D_L16_001BB718.inc"
};

MenuItem mp_stats_menu_item_2[1] = {
#include "data_inc/D_L16_001BB800.inc"
};

MenuItem mp_stats_menu_item_3[1] = {
#include "data_inc/D_L16_001BB8E8.inc"
};

MenuItem mp_stats_menu_item_4[1] = {
#include "data_inc/D_L16_001BB9D0.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress mp_stats_menu_pointers[6] = {
#include "data_inc/D_L16_001BBAB8.inc"
};

/* The renderer reads the items and selection together with the scroll and cursor settings. The trailing bytes are unidentified. */
PauseMenuStorage mp_stats_menu[1] = {
#include "data_inc/D_L16_001BBAD0.inc"
};

/* Skin choice written to the selected profile. */
u32 mp_profile_skin_index[1] = {0}; /* D_L16_001BBB80 */

/* Last empty profile slot found by the scan. */
s32 mp_free_profile_index[1] = {
#include "data_inc/D_L16_001BBB88.inc"
};

/* Counts occupied slots during the profile scan. */
s32 mp_used_profile_count[1] = {0}; /* D_L16_001BBB8C */

/* Cleared by the profile scan and tested by the menu. */
s32 mp_profile_status[1] = {0}; /* D_L16_001BBB90 */

/* The profile setup changes the enable flag of this menu item. */
MenuItem mp_profile_item[1] = {
#include "data_inc/D_L16_001BBBA0.inc"
};

/* Player setup clears the enabled field of this item. */
MenuItem mp_profile_menu_item_1[1] = {
#include "data_inc/D_L16_001BBC88.inc"
};

MenuItem mp_profile_menu_item_2[1] = {
#include "data_inc/D_L16_001BBD70.inc"
};

MenuItem mp_profile_menu_item_3[1] = {
#include "data_inc/D_L16_001BBE58.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress mp_profile_menu_pointers[4] = {
#include "data_inc/D_L16_001BBF40.inc"
};

u32 D_L16_001BBF50[2] = {0}; /* D_L16_001BBF50 */

/* The profile menu updates its cursor color while handling selection. */
PauseMenu mp_profile_menu[1] = {
#include "data_inc/D_L16_001BBF58.inc"
};

/* First slot in the rotating preview group. */
u32 mp_skin_preview_head[1] = {0}; /* D_L16_001BC000 */

u32 D_L16_001BC004[1] = {0}; /* D_L16_001BC004 */

/* Eye position passed to the preview camera. */
Vec4 mp_preview_eye[1] = {
#include "data_inc/D_L16_001BC008.inc"
};

/* Target passed to the preview camera. */
Vec4 mp_preview_target[1] = {
#include "data_inc/D_L16_001BC018.inc"
};

/* Preview camera up argument whose last word also supplies a model scale. */
Vec4 mp_preview_up[1] = {
#include "data_inc/D_L16_001BC028.inc"
};

/* Initial vertical translation of the preview object. */
f32 mp_preview_translation_y[1] = {
#include "data_inc/D_L16_001BC038.inc"
};

/* Copied into the keyed object during matrix setup. */
f32 mp_preview_initial_scale[1] = {
#include "data_inc/D_L16_001BC03C.inc"
};

/* First element supplies the vertical translation during matrix setup. */
MatchTranslation mp_preview_matrix_translation[1] = {
#include "data_inc/D_L16_001BC040.inc"
};

/* The match rules precede the option links and their text buffers. */
MatchOptions mp_match_options[1] = {
#include "data_inc/D_L16_001BC090.inc"
};

MenuItem mp_rules_menu_item_0[1] = {
#include "data_inc/D_L16_001BC120.inc"
};

MenuItem mp_rules_menu_item_1[1] = {
#include "data_inc/D_L16_001BC208.inc"
};

MenuItem mp_rules_menu_item_2[1] = {
#include "data_inc/D_L16_001BC2F0.inc"
};

MenuItem mp_rules_menu_item_3[1] = {
#include "data_inc/D_L16_001BC3D8.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress mp_match_rules_menu_pointers[4] = {
#include "data_inc/D_L16_001BC4C0.inc"
};

u32 D_L16_001BC4D0[2] = {0}; /* D_L16_001BC4D0 */

/* The renderer reads the items and selection together with the scroll and cursor settings. */
PauseMenu mp_match_rules_menu[1] = {
#include "data_inc/D_L16_001BC4D8.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress mp_setup_menu_pointers[4] = {
#include "data_inc/D_L16_001BC848.inc"
};

PauseMenu mp_setup_menu[1] = {
#include "data_inc/D_L16_001BC858.inc"
};

/* First preview slot in each player column. */
u32 mp_preview_heads[2] = {0}; /* D_L16_001BC900 */

/* The skin picker checks both player identifiers and the column timers. */
MatchPlayers mp_skin_selection[1] = {0}; /* D_L16_001BC908 */

/* Localized text passed to the setup dialog. */
TextAddress mp_setup_prompt[1] = {0}; /* D_L16_001BC940 */

/* First element sets the skin preview scale. */
f32 mp_skin_preview_scale[2] = {
#include "data_inc/D_L16_001BC9A4.inc"
};

/* First element is copied during scaled matrix initialization. */
f32 mp_scaled_preview_initial_value[3] = {
#include "data_inc/D_L16_001BC9AC.inc"
};

/* Selects a branch during the options update and is cleared on reset. */
s32 mp_pause_menu_state[1] = {0}; /* D_L16_001BC9C0 */

/* Unlock icons and drawing regions ending at an empty icon. */
MatchUnlockSlot mp_unlock_slots[9] = {
#include "data_inc/D_L16_001BC9D0.inc"
};

MenuItem mp_mode_menu_item_0[1] = {
#include "data_inc/D_L16_001BCAF0.inc"
};

/* Used as the last entry of the options pointer list. */
MenuItem mp_mode_menu_item_2[1] = {
#include "data_inc/D_L16_001BCDA8.inc"
};

/* The match mode changes the last entries of this menu list. */
DataAddress mp_mode_menu_items[4] = {
#include "data_inc/D_L16_001BCE90.inc"
};

PauseMenu mp_settings_menu[1] = {
#include "data_inc/D_L16_001BCEA0.inc"
};

/* First word selects an icon in the two rows of options. */
u32 mp_option_cursor[4] = {
#include "data_inc/D_L16_001BCF48.inc"
};

MenuItem mp_options_menu_item_0[1] = {
#include "data_inc/D_L16_001BCF58.inc"
};

MenuItem mp_options_menu_item_1[1] = {
#include "data_inc/D_L16_001BD040.inc"
};

MenuItem mp_options_menu_item_2[1] = {
#include "data_inc/D_L16_001BD128.inc"
};

MenuItem mp_options_menu_item_3[1] = {
#include "data_inc/D_L16_001BD210.inc"
};

MenuItem mp_options_menu_item_4[1] = {
#include "data_inc/D_L16_001BD2F8.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress mp_options_menu_pointers[6] = {
#include "data_inc/D_L16_001BD3E0.inc"
};

/* The options handler selects entries and updates the cursor color. */
PauseMenu mp_options_menu[1] = {
#include "data_inc/D_L16_001BD3F8.inc"
};

/* First counter wraps when it reaches the animation threshold. */
u16 mp_options_repeat_counter[6] = {
#include "data_inc/D_L16_001BD4A0.inc"
};

/* Sound played with parameters from the resolved record. */
DataAddress mp_weighted_selection_sound[1] = {0}; /* D_L16_001BE14C */
