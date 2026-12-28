/* Setup resolves six sound signatures and the accessor returns the indexed pointer. */
DataAddress level_sound_slots[6] = {0}; /* D_L01_001EF228 */

/* Each used volume contributes its mask when it contains the query point. */
TriggerVolumeMask trigger_volume_masks[32] = {0}; /* D_L01_001EF2C0 */

/* Bounds the volume tests and advances when adding a volume. */
u32 trigger_volume_count[1] = {0}; /* D_L01_001EF3C0 */

/* Selects the sound update using the same matrix for both arguments. */
u8 sound_use_shared_matrix[1] = {0}; /* D_L01_001EF40E */

/* Supplied when opening the sound test screen. */
s32 sound_test_argument[1] = {0}; /* D_L01_001EF414 */

/* Countdown set when scaling sound and music volume. */
s32 volume_update_delay[1] = {0}; /* D_L01_001F3FB4 */

/* Selects the row used for preview scale. */
u8 sound_test_variant[1] = {0}; /* D_L01_001F455D */

u16 D_L01_001F455E[1] = {0}; /* D_L01_001F455E */

/* Played at the preview position when opening the sound test. */
DataAddress sound_test_open_sound[1] = {0}; /* D_L01_001F4560 */

/* The preview advances the leading angle before building a rotation. */
SoundPreviewSettings sound_test_angle[1] = {
#include "data_inc/D_L01_001F4568.inc"
};

/* Stream selection stores the current bank index in the leading signed word. */
u16 stream_bank_index[] = {
#include "data_inc/D_L01_001F457C.inc"
};

/* Selected for playback when the player is out of water. */
DataAddress player_land_state_sound[1] = {0}; /* D_L01_001F45FC */

/* Player state changes play this cached sound on the model. */
DataAddress player_state_sound_a[1] = {0}; /* D_L01_001F4600 */

/* State entry plays this sound through the player model. */
DataAddress player_state_sound_b[1] = {0}; /* D_L01_001F4604 */

/* Player and hero updates play this sound on the body. */
DataAddress player_movement_state_sound[1] = {0}; /* D_L01_001F4608 */

/* Sound setup caches this pointer for positional playback. */
DataAddress player_action_sound[1] = {0}; /* D_L01_001F460C */

/* Playback reads parameters from this cached sound. */
DataAddress player_hover_entry_sound[1] = {0}; /* D_L01_001F4610 */

/* Player state entry plays this cached sound. */
DataAddress player_state_sound_c[1] = {0}; /* D_L01_001F4618 */

u32 D_L01_001F461C[1] = {0}; /* D_L01_001F461C */

/* The exposure meter uses looping sounds and a final sound. */
DataAddress exposure_sounds[4] = {0}; /* D_L01_001F4620 */

/* The leading sound pointer is read when preparing slide effects. */
u32 slide_controller_sound[3] = {
#include "data_inc/D_L01_001F47C0.inc"
};

/* Jet setup resolves this sound for positional playback at the player. */
DataAddress player_jet_sound[1] = {0}; /* D_L01_001F48A4 */

/* Player part reset resolves this sound by signature. */
DataAddress player_part_sound[1] = {0}; /* D_L01_001F49F0 */

/* Player state entry selects this sound in water. */
DataAddress player_water_state_sound[1] = {0}; /* D_L01_001F49F4 */

/* Played with the voice slot of a new timed effect. */
u32 timed_effect_sound[3] = {
#include "data_inc/D_L01_001F60B8.inc"
};

/* Sound pointer cached and returned through the second argument */
u32 cached_sound_lookup[1] = {0}; /* D_L01_001F61FC */

/* First byte guards the cached sound lookup */
u8 sound_lookup_initialized[] = {
#include "data_inc/D_L01_001F6200.inc"
};

/* Selects the record length when reading a sprite stream. */
u8 sprite_stream_has_links[1] = {0}; /* D_L01_001FBDF6 */

/* Text labels indexed by the audio mode setting. */
u32 audio_mode_labels[5] = {
#include "data_inc/D_L01_001FE388.inc"
};

/* Set during menu setup and checked to end timed help early. */
u8 stop_timed_help[1] = {0}; /* D_L01_00200CEC */

/* Called near the input limit to obtain a new limit. */
u32 stream_refill_callback[1] = {0}; /* D_L01_00206D84 */

/* Updated by the callback as the input cursor approaches it. */
u32 stream_refill_limit[] = {
#include "data_inc/D_L01_00206D88.inc"
};

/* Counts handles to unload when flushing sound banks. */
s32 loaded_sound_bank_count[1] = {0}; /* D_L01_00206E90 */

u32 D_L01_00206E94[1] = {0}; /* D_L01_00206E94 */

/* Bank handles indexed by group and alternating slot. */
s32 sound_bank_handles[4] = {0}; /* D_L01_00206E98 */

/* Alternating replacement index for each bank group. */
s32 sound_bank_slot[] = {
#include "data_inc/D_L01_00206EA8.inc"
};

/* Cached sound record used for positional playback. */
DataAddress area_attack_cached_sound[1] = {0}; /* D_L01_00206F2C */

/* Cached record used to play the area attack hit sound. */
u32 area_attack_hit_sound[1] = {0}; /* D_L01_00206F30 */

/* Cached resource passed to the launched object setup. */
AddressBlock32 area_attack_sound[1] = {
#include "data_inc/D_L01_00206F34.inc"
};

/* Address of the record checked and filled by the slot owner. */
u32 stream_control_address[1] = {0}; /* D_L01_00207064 */

/* First word identifies the caller allowed to update or release the slot. */
s32 stream_slot_owner[3] = {
#include "data_inc/D_L01_00207068.inc"
};

/* Remaining bytes in the current texture transfer. */
u32 texture_stream_bytes_left[1] = {0}; /* D_L01_00207074 */

/* Destination address advanced after copying each chunk. */
u32 texture_stream_destination[1] = {0}; /* D_L01_00207078 */

/* Source offset advanced after each texture chunk. */
s32 texture_stream_offset[1] = {0}; /* D_L01_0020707C */

/* Phase of the texture streaming system. */
s32 texture_stream_state[1] = {0}; /* D_L01_00207080 */

/* Index of the active texture request or a negative idle value. */
s32 texture_stream_slot[1] = {
#include "data_inc/D_L01_00207084.inc"
};

/* Records successful setup until the corresponding release call. */
u8 texture_stream_setup_pending[1] = {0}; /* D_L01_00207088 */

/* First word points to the current stream request record. */
u32 stream_request_address[2] = {
#include "data_inc/D_L01_00207094.inc"
};

/* Selects the next step while polling a file request. */
s32 stream_request_state[1] = {0}; /* D_L01_0020709C */

/* First word holds the handle used for polling and reading. */
u32 stream_request_handle[] = {
#include "data_inc/D_L01_002070A0.inc"
};

/* Acid bomb playback selects a resolved sound by slot. */
DataAddress acid_bomb_sounds[3] = {0}; /* D_L01_002070D0 */

/* Cached sound record passed with its playback parameters. */
DataAddress projectile_sound[1] = {0}; /* D_L01_0020712C */

/* Start of the resolved sound pointers indexed by the mine update. */
u32 bee_mine_sounds[1] = {0}; /* D_L01_002071D4 */

/* Sound record played by the mine update. */
u32 bee_mine_sound[] = {
#include "data_inc/D_L01_002071D8.inc"
};

/* Played at the shot position when available. */
u32 blaster_shot_sound[1] = {0}; /* D_L01_00207214 */

/* Played by the weapon update with a voice handle. */
u32 blitz_gun_sound[1] = {0}; /* D_L01_002072DC */

/* Receives a copy of the resolved sound pointer. */
DataAddress paired_sound_first_cache[1] = {0}; /* D_L01_00207474 */

/* Receives the same resolved sound pointer as the earlier slot. */
DataAddress paired_sound_second_cache[1] = {0}; /* D_L01_0020748C */

/* Sound pointer used while adjusting the zoom. */
u32 crossbow_zoom_sound[3] = {
#include "data_inc/D_L01_00207538.inc"
};

/* The explosive bee plays this resolved sound. */
DataAddress explosive_bee_sound[1] = {0}; /* D_L01_002077E4 */

/* Cached sound pointer read during effect update. */
DataAddress fire_sound[1] = {0}; /* D_L01_0020789C */

/* Break effect plays the sound referenced by the first word. */
u32 boat_sound[] = {
#include "data_inc/D_L01_002085A4.inc"
};

/* Geyser setup stores a resolved sound pointer here. */
AddressBlock8 door_target_sound[1] = {
#include "data_inc/D_L01_002085B4.inc"
};

/* Sound setup writes a pointer at the start. */
u32 controller_sound[] = {
#include "data_inc/D_L01_002085C4.inc"
};

/* Sound pointer used with the waterfall voice. */
u32 waterfall_sound[1] = {0}; /* D_L01_002085E4 */

/* Stream instance pointer cleared on teardown. */
u32 atrac_current_instance[1] = {0}; /* D_L01_002085F4 */

/* Stream instance checked for active playback. */
u32 atrac_playback_instance[1] = {0}; /* D_L01_002085F8 */

u32 D_L01_002085FC[1] = {0}; /* D_L01_002085FC */

/* Name buffer passed to stream playback when nonempty. */
char atrac_stream_name[256] = {0}; /* D_L01_00208600 */

/* Positive delay counted down after stream setup. */
s32 atrac_start_countdown[1] = {0}; /* D_L01_00208700 */

/* First word holds a future frame for the stream test. */
u32 atrac_frame_threshold[] = {
#include "data_inc/D_L01_00208704.inc"
};

/* Effect code reads parameters through the leading pointer. */
u32 luna_camera_sound[] = {
#include "data_inc/D_L01_00208714.inc"
};

/* Elevator setup indexes a table of records by kind. */
u32 elevator_sound[] = {
#include "data_inc/D_L01_00208738.inc"
};

/* Sound pointer used during weapon update. */
u32 mootator_sound[1] = {0}; /* D_L01_002087A0 */

/* Global sound pointer resolved on first use. */
DataAddress cached_positional_sound[1] = {0}; /* D_L01_00208960 */

/* Object setup sets the leading flag once. */
u8 positional_sound_failure[8] = {
#include "data_inc/D_L01_00208964.inc"
};

/* Timed effect setup caches a sound pointer. */
DataAddress timed_object_effect_sound[1] = {0}; /* D_L01_0020896C */

/* Sound checked during the reload countdown. */
u32 ryno_reload_sound[2] = {
#include "data_inc/D_L01_00208BF4.inc"
};

/* Weapon code reads positional sound parameters through this pointer. */
DataAddress rocket_impact_sound[1] = {0}; /* D_L01_00208BFC */

/* Sound pointer checked before rocket playback. */
u32 ryno_rocket_sound[1] = {0}; /* D_L01_00208C00 */

/* Sound setup caches the resolved pointer at the start. */
AddressBlock8 projectile_positional_sound[1] = {
#include "data_inc/D_L01_00208CF4.inc"
};

/* Sound pointer resolved during rocket setup. */
u32 shock_rocket_sound[1] = {0}; /* D_L01_00208CFC */

/* Three sound pointers resolved by index and used for playback. */
u32 weapon_sound_slots[3] = {0}; /* D_L01_00208E00 */

/* The teleporter plays this resolved sound. */
DataAddress teleporter_sound[1] = {0}; /* D_L01_00208E4C */

/* Pickup code uses the leading word as a sound reference. */
u32 titanium_bolt_sound[] = {
#include "data_inc/D_L01_00208E70.inc"
};

u8 D_L01_00208E7C[1] = {0}; /* D_L01_00208E7C */

u8 D_L01_00208E7D[1] = {0}; /* D_L01_00208E7D */

/* Sound pointer cached during robot setup. */
u32 tm_robot_sound[] = {
#include "data_inc/D_L01_00208E8C.inc"
};

/* Sound passed to playback for the ground strike. */
u32 ground_strike_sound[1] = {0}; /* D_L01_00208FB0 */

/* Positional sound played at the object during particle emission. */
u32 object_particle_sound[1] = {0}; /* D_L01_00208FC4 */

/* Setup resolves the first six sound keys into a separate table. */
LevelSoundHashStorage level_sound_hash[1] = {
#include "data_inc/D_L01_0020B928.inc"
};

/* First eight hashes are resolved to sound pointers. */
u32 settings_sound_hash[] = {
#include "data_inc/D_L01_0020C788.inc"
};

/* Shared data passed after the child count. */
AddressBlock8 record_sound_callbacks[1] = {
#include "data_inc/D_L01_0020D090.inc"
};

/* Five sound keys resolved during vehicle setup. */
u32 bot_flinger_sound_hashes[5] = {
#include "data_inc/D_L01_0020DAB8.inc"
};

/* Four signatures resolved into sound pointers during setup. */
u32 swing_sound_signatures[4] = {
#include "data_inc/D_L01_0020DBD8.inc"
};

/* Passed with the selected stream language. */
char stream_language_name[25] = {
#include "data_inc/D_L01_00212D58.inc"
};

char sound_config_key_8[5] = {
#include "data_inc/D_L01_00217A38.inc"
};

u8 D_L01_00217A3D[3] = {0}; /* D_L01_00217A3D */

u32 D_L01_00217A40[1] = {
#include "data_inc/D_L01_00217A40.inc"
};

u32 D_L01_00217A44[3] = {
#include "data_inc/D_L01_00217A44.inc"
};

char sound_config_key_9[5] = {
#include "data_inc/D_L01_00217A50.inc"
};

u8 D_L01_00217A55[3] = {0}; /* D_L01_00217A55 */

u32 D_L01_00217A58[1] = {
#include "data_inc/D_L01_00217A58.inc"
};

u32 D_L01_00217A5C[3] = {
#include "data_inc/D_L01_00217A5C.inc"
};

char sound_config_key_10[6] = {
#include "data_inc/D_L01_00217A68.inc"
};

u16 D_L01_00217A6E[1] = {0}; /* D_L01_00217A6E */

u32 D_L01_00217A70[1] = {
#include "data_inc/D_L01_00217A70.inc"
};

u32 D_L01_00217A74[3] = {
#include "data_inc/D_L01_00217A74.inc"
};

char sound_config_key_11[7] = {
#include "data_inc/D_L01_00217A80.inc"
};

u8 D_L01_00217A87[1] = {0}; /* D_L01_00217A87 */

u32 D_L01_00217A88[1] = {
#include "data_inc/D_L01_00217A88.inc"
};

u32 D_L01_00217A8C[3] = {
#include "data_inc/D_L01_00217A8C.inc"
};

char sound_config_key_12[6] = {
#include "data_inc/D_L01_00217A98.inc"
};

u16 D_L01_00217A9E[1] = {0}; /* D_L01_00217A9E */

u32 D_L01_00217AA0[1] = {
#include "data_inc/D_L01_00217AA0.inc"
};

u32 D_L01_00217AA4[3] = {
#include "data_inc/D_L01_00217AA4.inc"
};

char sound_config_key_13[5] = {
#include "data_inc/D_L01_00217AB0.inc"
};

u8 D_L01_00217AB5[3] = {0}; /* D_L01_00217AB5 */

u32 D_L01_00217AB8[1] = {
#include "data_inc/D_L01_00217AB8.inc"
};

u32 D_L01_00217ABC[3] = {
#include "data_inc/D_L01_00217ABC.inc"
};

char sound_config_key_14[4] = {
#include "data_inc/D_L01_00217AC8.inc"
};

u32 D_L01_00217ACC[1] = {0}; /* D_L01_00217ACC */

u32 D_L01_00217AD0[1] = {
#include "data_inc/D_L01_00217AD0.inc"
};

u32 D_L01_00217AD4[3] = {
#include "data_inc/D_L01_00217AD4.inc"
};

char sound_config_key_15[8] = {
#include "data_inc/D_L01_00217AE0.inc"
};

u32 D_L01_00217AE8[1] = {
#include "data_inc/D_L01_00217AE8.inc"
};

u32 D_L01_00217AEC[3] = {
#include "data_inc/D_L01_00217AEC.inc"
};

char sound_config_key_16[9] = {
#include "data_inc/D_L01_00217AF8.inc"
};

u8 D_L01_00217B01[7] = {0}; /* D_L01_00217B01 */

u32 D_L01_00217B08[1] = {
#include "data_inc/D_L01_00217B08.inc"
};

u32 D_L01_00217B0C[3] = {
#include "data_inc/D_L01_00217B0C.inc"
};

char sound_config_key_17[11] = {
#include "data_inc/D_L01_00217B18.inc"
};

u8 D_L01_00217B23[5] = {0}; /* D_L01_00217B23 */

u32 D_L01_00217B28[1] = {
#include "data_inc/D_L01_00217B28.inc"
};

/* Each key is resolved into a corresponding output slot. */
AcidSoundKeys acid_bomb_sound_keys[1] = {
#include "data_inc/D_L01_0021AE80.inc"
};

/* Voice request when the owners match under the first flag. */
char pickup_owner_voice[23] = {
#include "data_inc/D_L01_0021FB68.inc"
};

u8 D_L01_0021FB7F[1] = {0}; /* D_L01_0021FB7F */

/* Voice request after the extra owner state check. */
char pickup_state_voice[19] = {
#include "data_inc/D_L01_0021FB80.inc"
};

/* Indexed gain distance limits falloff and volume step. */
PositionalSoundRow positional_sound_settings[6] = {
#include "data_inc/D_L01_00222A20.inc"
};

/* Format used when opening level music. */
char level_music_format[7] = {
#include "data_inc/D_L01_002237F0.inc"
};

u8 D_L01_002237F7[1] = {0}; /* D_L01_002237F7 */

/* Format used to build the localized audio name. */
char localized_audio_format[12] = {
#include "data_inc/D_L01_002237F8.inc"
};

/* Passed to the lookup routine with an entry count of three. */
s32 actor_reset_sound_keys[] = {
#include "data_inc/D_L01_00224E48.inc"
};

/* Sound data passed with the local muzzle point. */
u32 shock_rocket_sound_data[34] = {
#include "data_inc/D_L01_00226CE0.inc"
};

/* Starts with keys resolved into a parallel array of handles. */
SoundKeyTriple suck_cannon_sound_keys[1] = {
#include "data_inc/D_L01_00227A80.inc"
};

/* Sound resolved at initialization and played on a body state change. */
u32 bot_flinger_state_sound_a[1] = {0}; /* D_L02_0020922C */

/* Second sound played by the body state routine. */
u32 bot_flinger_state_sound_b[1] = {0}; /* D_L02_00209230 */

/* Sound started through the steering voice slot. */
u32 bot_flinger_turn_sound[1] = {0}; /* D_L02_00209234 */

/* Indexed sound handles including the firing sound. */
u32 bot_flinger_sounds[5] = {0}; /* D_L02_00209238 */

/* The shot uses this resolved sound for playback. */
DataAddress bury_blossom_sound[1] = {0}; /* D_L02_0021C4CC */

/* Sound played through the projectile voice slot. */
u32 bury_blossom_voice_sound[] = {
#include "data_inc/D_L02_0021C4D0.inc"
};

/* Cached sound pointer read by the indexed effect update. */
DataAddress scene_timed_action_sound[1] = {0}; /* D_L02_0021C624 */

/* Sound pointer resolved during setup and read by the playback routine. */
AddressBlock12 scene_state_change_sound[1] = {
#include "data_inc/D_L02_0021C628.inc"
};

/* Cached sound read when the berry explodes. */
u32 berry_explosion_sound[2] = {
#include "data_inc/D_L02_0021C93C.inc"
};

/* Low half copied to the sprout sound field. */
u32 explode_sprout_sound_index[1] = {
#include "data_inc/D_L02_0021C944.inc"
};

/* Sound cache in the hit routine and byte flags in another module. */
u32 area_attack_hit_sound_data[] = {
#include "data_inc/D_L02_0021CBC0.inc"
};

/* Holds a resolved sound handle. */
AddressBlock8 linked_joint_sound_data[1] = {
#include "data_inc/D_L02_0021DC7C.inc"
};

/* Voice odds selected when the index is six. */
s32 kalidon_voice_odds_six[1] = {
#include "data_inc/D_L03_00220FDC.inc"
};

/* Voice odds selected when the index is three. */
s32 kalidon_voice_odds_three[1] = {
#include "data_inc/D_L03_00220FE0.inc"
};

u32 D_L03_00220FE4[1] = {0}; /* D_L03_00220FE4 */

DataAddress level_voice_paths_3[13] = {
#include "data_inc/D_L03_00220FE8.inc"
};

u32 D_L03_0022101C[1] = {0}; /* D_L03_0022101C */

DataAddress level_voice_paths_6[10] = {
#include "data_inc/D_L03_00221020.inc"
};

VoiceSetRow level_voice_line_sets[25] = {
#include "data_inc/D_L03_00221048.inc"
};

/* Delay loaded by the voice line update. */
s32 level_voice_delay[1] = {
#include "data_inc/D_L03_00221174.inc"
};

/* First entry copied on voice line activation. */
s32 level_voice_initial_values[] = {
#include "data_inc/D_L03_00221178.inc"
};

/* The showcase uses the opening sound pointer when the glass breaks. */
AddressBlock36 kalidon_showcase_break_sound[1] = {
#include "data_inc/D_L03_002214EC.inc"
};

/* The first word holds the sound played through the boss voice slot. */
AddressBlock12 mungo_boss_voice[1] = {
#include "data_inc/D_L03_002216F4.inc"
};

/* The first word caches a sound whose distance limits are set at lookup. */
AddressBlock8 mushroom_cloud_sound_slot[1] = {
#include "data_inc/D_L03_00221754.inc"
};

/* The polarizer platform starts this sound when the playback slot is free. */
AddressBlock8 polarizer_platform_sound_slot[1] = {
#include "data_inc/D_L03_0022190C.inc"
};

/* Sound lookup writes the first word. */
AddressBlock16 kalidon_sound_lookup_slot[1] = {
#include "data_inc/D_L03_00222514.inc"
};

/* Lookup uses the first word and playback takes the four floats. */
KalidonSoundPreset kalidon_sound_presets[6] = {
#include "data_inc/D_L03_0023B108.inc"
};

char level_voice_path_3_0[28] = {
#include "data_inc/D_L03_0023C3E8.inc"
};

u32 D_L03_0023C404[1] = {0}; /* D_L03_0023C404 */

char level_voice_path_3_1[28] = {
#include "data_inc/D_L03_0023C408.inc"
};

u32 D_L03_0023C424[1] = {0}; /* D_L03_0023C424 */

char level_voice_path_3_2[28] = {
#include "data_inc/D_L03_0023C428.inc"
};

u32 D_L03_0023C444[1] = {0}; /* D_L03_0023C444 */

char level_voice_path_3_3[28] = {
#include "data_inc/D_L03_0023C448.inc"
};

u32 D_L03_0023C464[1] = {0}; /* D_L03_0023C464 */

char level_voice_path_3_4[28] = {
#include "data_inc/D_L03_0023C468.inc"
};

u32 D_L03_0023C484[1] = {0}; /* D_L03_0023C484 */

char level_voice_path_3_5[28] = {
#include "data_inc/D_L03_0023C488.inc"
};

u32 D_L03_0023C4A4[1] = {0}; /* D_L03_0023C4A4 */

char level_voice_path_3_6[28] = {
#include "data_inc/D_L03_0023C4A8.inc"
};

u32 D_L03_0023C4C4[1] = {0}; /* D_L03_0023C4C4 */

char level_voice_path_3_7[28] = {
#include "data_inc/D_L03_0023C4C8.inc"
};

u32 D_L03_0023C4E4[1] = {0}; /* D_L03_0023C4E4 */

char level_voice_path_3_8[28] = {
#include "data_inc/D_L03_0023C4E8.inc"
};

u32 D_L03_0023C504[1] = {0}; /* D_L03_0023C504 */

char level_voice_path_3_9[28] = {
#include "data_inc/D_L03_0023C508.inc"
};

u32 D_L03_0023C524[1] = {0}; /* D_L03_0023C524 */

char level_voice_path_3_10[28] = {
#include "data_inc/D_L03_0023C528.inc"
};

u32 D_L03_0023C544[1] = {0}; /* D_L03_0023C544 */

char level_voice_path_3_11[28] = {
#include "data_inc/D_L03_0023C548.inc"
};

u32 D_L03_0023C564[1] = {0}; /* D_L03_0023C564 */

char level_voice_path_3_12[28] = {
#include "data_inc/D_L03_0023C568.inc"
};

u32 D_L03_0023C584[1] = {0}; /* D_L03_0023C584 */

char level_voice_path_6_0[28] = {
#include "data_inc/D_L03_0023C588.inc"
};

u32 D_L03_0023C5A4[1] = {0}; /* D_L03_0023C5A4 */

char level_voice_path_6_1[28] = {
#include "data_inc/D_L03_0023C5A8.inc"
};

u32 D_L03_0023C5C4[1] = {0}; /* D_L03_0023C5C4 */

char level_voice_path_6_2[28] = {
#include "data_inc/D_L03_0023C5C8.inc"
};

u32 D_L03_0023C5E4[1] = {0}; /* D_L03_0023C5E4 */

char level_voice_path_6_3[28] = {
#include "data_inc/D_L03_0023C5E8.inc"
};

u32 D_L03_0023C604[1] = {0}; /* D_L03_0023C604 */

char level_voice_path_6_4[28] = {
#include "data_inc/D_L03_0023C608.inc"
};

u32 D_L03_0023C624[1] = {0}; /* D_L03_0023C624 */

char level_voice_path_6_5[28] = {
#include "data_inc/D_L03_0023C628.inc"
};

u32 D_L03_0023C644[1] = {0}; /* D_L03_0023C644 */

char level_voice_path_6_6[28] = {
#include "data_inc/D_L03_0023C648.inc"
};

u32 D_L03_0023C664[1] = {0}; /* D_L03_0023C664 */

char level_voice_path_6_7[28] = {
#include "data_inc/D_L03_0023C668.inc"
};

u32 D_L03_0023C684[1] = {0}; /* D_L03_0023C684 */

char level_voice_path_6_8[28] = {
#include "data_inc/D_L03_0023C688.inc"
};

u32 D_L03_0023C6A4[1] = {0}; /* D_L03_0023C6A4 */

char level_voice_path_6_9[28] = {
#include "data_inc/D_L03_0023C6A8.inc"
};

/* Resolved sound with distance limits set before playback. */
DataAddress survival_bot_teleport_sound[1] = {0}; /* D_L04_002225F4 */

AddressBlock12 outpost_homing_projectile_sound[1] = {
#include "data_inc/D_L05_001F764C.inc"
};

/* First word holds the resolved sound played at the pad. */
AddressBlock8 outpost_portal_state_sound[1] = {
#include "data_inc/D_L05_001F78CC.inc"
};

/* Probe sweep reads the resolved sound pointer at the start. */
AddressBlock16 caster_sweep_sound[1] = {
#include "data_inc/D_L06_001F6384.inc"
};

/* Sentry turret stores playback in its charge voice. */
DataAddress sentry_turret_charge_sound[1] = {0}; /* D_L06_001F7BB4 */

/* Sentry turret stores playback in its hum voice. */
DataAddress sentry_turret_hum_sound[1] = {0}; /* D_L06_001F7BB8 */

/* The torso rocket uses this resolved sound. */
DataAddress torso_rocket_sound[1] = {0}; /* D_L06_001F7E3C */

/* Burst effect plays the sound referenced at the start. */
u32 torso_burst_sound[] = {
#include "data_inc/D_L06_001F7E40.inc"
};

/* Starting a beam uses the leading sound pointer for its voice. */
u32 dreamtime_beam_sound[] = {
#include "data_inc/D_L07_0021BD68.inc"
};

/* Door logic plays this preset without retaining a voice. */
DataAddress dreamtime_door_sound_a[1] = {0}; /* D_L07_0021D55C */

/* Door logic tracks playback of the leading sound pointer. */
u32 dreamtime_door_sound_b[5] = {
#include "data_inc/D_L07_0021D560.inc"
};

/* Leading sound pointer used for tracked playback. */
AddressBlock48 elite_clone_speedy_state_sound[1] = {
#include "data_inc/D_L08_00250ACC.inc"
};

/* Leading pointer supplies positional audio at the break. */
u32 dayni_break_sound[4] = {
#include "data_inc/D_L08_00252064.inc"
};

/* Leading pointer supplies positional audio at the frame position. */
AddressBlock8 dayni_state_position_sound[1] = {
#include "data_inc/D_L08_0025207C.inc"
};

u8 D_L16_001B855C[1] = {0}; /* D_L16_001B855C */

u8 D_L16_001B855D[1] = {0}; /* D_L16_001B855D */

/* Played when linking a character to the object. */
DataAddress mounted_link_sound[1] = {0}; /* D_L17_001B1568 */

/* Played when clearing the character link. */
DataAddress mounted_release_sound[1] = {0}; /* D_L17_001B156C */

/* Started when the steering sound slot is empty. */
DataAddress mounted_steering_sound[1] = {0}; /* D_L17_001B1570 */
