/* RAC5 role
 * Symbol: func_116028
 * Name: __static_initialization_SmokeEffects
 * Kind: inferred
 * Subsystem: Giant Clank / Smoke effects
 * Confidence: medium
 * Behavior: Static initialiser of the smoke effect module, run only for the
 *   default priority 0xFFFF with the initialise flag. Sets an identity record
 *   and builds twenty constant setting records: twelve effects around a point,
 *   one puff with plain smoke and seven effects along a segment. Each record
 *   holds the rate, radius, size, life, speed, brightness and color of its
 *   sprites, streaks and smoke and the size and colors of a short flash.
 * Evidence: The small function at LEVEL_15 0x119B88 calls it with (1,
 *   0xFFFF), the frame of the accepted static initialisers. The accepted
 *   emitters at LEVEL_15 0x114220, 0x114D78 and 0x115798 read the same offsets
 *   as rate, radius range and particle type, and pointers to the records stand
 *   in data tables beside their texture numbers. The original module name is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x116028, LEVEL_21.REL + 0x116028; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x116028 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Quat;

/* One effect around a moving point: drifting sprites, streaks, lit smoke and a flash. */
typedef struct {
    float duration_000;
    float sprite_rate_004;
    float sprite_radius_min_008;
    float sprite_radius_max_00C;
    float sprite_size_min_010;
    float sprite_size_max_014;
    float sprite_life_min_018;
    float sprite_life_max_01C;
    float sprite_speed_min_020;
    float sprite_speed_max_024;
    float sprite_bright_min_028;
    float sprite_bright_max_02C;
    float sprite_pull_030;
    unsigned int sprite_color_034;
    float sprite_wind_growth_038;
    float sprite_wind_start_03C;
    float sprite_interval_040;
    float streak_rate_044;
    float streak_radius_min_048;
    float streak_radius_max_04C;
    float streak_size_min_050;
    float streak_size_max_054;
    float streak_life_min_058;
    float streak_life_max_05C;
    float streak_speed_min_060;
    float streak_speed_max_064;
    float streak_bright_min_068;
    float streak_bright_max_06C;
    float streak_pull_070;
    float streak_stretch_074;
    unsigned int streak_color_078;
    float streak_wind_growth_07C;
    float streak_wind_start_080;
    float streak_interval_084;
    float smoke_rate_088;
    float smoke_radius_min_08C;
    float smoke_radius_max_090;
    float smoke_scale_094;
    float smoke_size_min_098;
    float smoke_size_max_09C;
    float smoke_life_min_0A0;
    float smoke_life_max_0A4;
    float smoke_speed_min_0A8;
    float smoke_speed_max_0AC;
    float smoke_base_0B0;
    float smoke_ambient_0B4;
    float smoke_shade_0B8;
    float smoke_diffuse_0BC;
    unsigned int smoke_color_0C0;
    Vec3 smoke_axis_0C4;
    float smoke_lift_0D0;
    float smoke_drag_0D4;
    float smoke_fire_start_0D8;
    float smoke_fire_end_0DC;
    float smoke_soot_start_0E0;
    float smoke_soot_end_0E4;
    float smoke_fade_rate_0E8;
    float smoke_wind_growth_0EC;
    float smoke_wind_start_0F0;
    float smoke_interval_0F4;
    float flash_life_0F8;
    float flash_size_start_0FC;
    float flash_size_end_100;
    unsigned int flash_color_start_104;
    unsigned int flash_color_end_108;
    int flash_depth_10C;
    float flash_fade_time_110;
    float flash_rate_114;
    float flash_size_118;
    float flash_size_change_11C;
    float flash_red_120;
    float flash_red_change_124;
    float flash_green_128;
    float flash_green_change_12C;
    float flash_blue_130;
    float flash_blue_change_134;
    float flash_alpha_138;
    float flash_fade_scale_13C;
} BurstEffect;

/* The same with plain smoke sprites. */
typedef struct {
    float duration_000;
    float sprite_rate_004;
    float sprite_radius_min_008;
    float sprite_radius_max_00C;
    float sprite_size_min_010;
    float sprite_size_max_014;
    float sprite_life_min_018;
    float sprite_life_max_01C;
    float sprite_speed_min_020;
    float sprite_speed_max_024;
    float sprite_bright_min_028;
    float sprite_bright_max_02C;
    float sprite_pull_030;
    unsigned int sprite_color_034;
    float sprite_wind_growth_038;
    float sprite_wind_start_03C;
    float sprite_interval_040;
    float streak_rate_044;
    float streak_radius_min_048;
    float streak_radius_max_04C;
    float streak_size_min_050;
    float streak_size_max_054;
    float streak_life_min_058;
    float streak_life_max_05C;
    float streak_speed_min_060;
    float streak_speed_max_064;
    float streak_bright_min_068;
    float streak_bright_max_06C;
    float streak_pull_070;
    float streak_stretch_074;
    unsigned int streak_color_078;
    float streak_wind_growth_07C;
    float streak_wind_start_080;
    float streak_interval_084;
    float smoke_rate_088;
    float smoke_radius_min_08C;
    float smoke_radius_max_090;
    float smoke_size_min_094;
    float smoke_size_max_098;
    float smoke_life_min_09C;
    float smoke_life_max_0A0;
    float smoke_speed_min_0A4;
    float smoke_speed_max_0A8;
    unsigned int smoke_color_0AC;
    float smoke_lift_0B0;
    float smoke_drag_0B4;
    float smoke_scale_start_0B8;
    float smoke_scale_growth_0BC;
    float smoke_fade_rate_0C0;
    float smoke_wind_growth_0C4;
    float smoke_wind_start_0C8;
    float smoke_interval_0CC;
    float flash_life_0D0;
    float flash_size_start_0D4;
    float flash_size_end_0D8;
    unsigned int flash_color_start_0DC;
    unsigned int flash_color_end_0E0;
    int flash_depth_0E4;
    float flash_fade_time_0E8;
    float flash_rate_0EC;
    float flash_size_0F0;
    float flash_size_change_0F4;
    float flash_red_0F8;
    float flash_red_change_0FC;
    float flash_green_100;
    float flash_green_change_104;
    float flash_blue_108;
    float flash_blue_change_10C;
    float flash_alpha_110;
    float flash_fade_scale_114;
} PuffEffect;

/* One effect along a segment; its sprites and streaks also have a range of speed along the axis. */
typedef struct {
    float range_000;
    float sprite_rate_004;
    float sprite_radius_min_008;
    float sprite_radius_max_00C;
    float sprite_up_min_010;
    float sprite_up_max_014;
    float sprite_size_min_018;
    float sprite_size_max_01C;
    float sprite_life_min_020;
    float sprite_life_max_024;
    float sprite_speed_min_028;
    float sprite_speed_max_02C;
    float sprite_bright_min_030;
    float sprite_bright_max_034;
    float sprite_pull_038;
    unsigned int sprite_color_03C;
    float sprite_wind_growth_040;
    float sprite_wind_start_044;
    float sprite_interval_048;
    float streak_rate_04C;
    float streak_radius_min_050;
    float streak_radius_max_054;
    float streak_up_min_058;
    float streak_up_max_05C;
    float streak_size_min_060;
    float streak_size_max_064;
    float streak_life_min_068;
    float streak_life_max_06C;
    float streak_speed_min_070;
    float streak_speed_max_074;
    float streak_bright_min_078;
    float streak_bright_max_07C;
    float streak_pull_080;
    float streak_stretch_084;
    unsigned int streak_color_088;
    float streak_wind_growth_08C;
    float streak_wind_start_090;
    float streak_interval_094;
    float smoke_rate_098;
    float smoke_radius_min_09C;
    float smoke_radius_max_0A0;
    float smoke_scale_0A4;
    float smoke_size_min_0A8;
    float smoke_size_max_0AC;
    float smoke_life_min_0B0;
    float smoke_life_max_0B4;
    float smoke_speed_min_0B8;
    float smoke_speed_max_0BC;
    float smoke_base_0C0;
    float smoke_ambient_0C4;
    float smoke_shade_0C8;
    float smoke_diffuse_0CC;
    unsigned int smoke_color_0D0;
    Vec3 smoke_axis_0D4;
    float smoke_lift_0E0;
    float smoke_drag_0E4;
    float smoke_fire_start_0E8;
    float smoke_fire_end_0EC;
    float smoke_soot_start_0F0;
    float smoke_soot_end_0F4;
    float smoke_fade_rate_0F8;
    float smoke_wind_growth_0FC;
    float smoke_wind_start_100;
    float smoke_interval_104;
    float flash_life_108;
    float flash_size_start_10C;
    float flash_size_end_110;
    unsigned int flash_color_start_114;
    unsigned int flash_color_end_118;
    int flash_depth_11C;
    float flash_fade_time_120;
    float flash_rate_124;
    float flash_size_128;
    float flash_size_change_12C;
    float flash_red_130;
    float flash_red_change_134;
    float flash_green_138;
    float flash_green_change_13C;
    float flash_blue_140;
    float flash_blue_change_144;
    float flash_alpha_148;
    float flash_fade_scale_14C;
} BeamEffect;

extern Quat D_002F0B58;
extern BurstEffect D_002F0B68;
extern BurstEffect D_002F0CA8;
extern BurstEffect D_002F0DE8;
extern BurstEffect D_002F0F28;
extern BurstEffect D_002F1068;
extern BurstEffect D_002F11A8;
extern BurstEffect D_002F12E8;
extern BurstEffect D_002F1428;
extern BurstEffect D_002F1568;
extern BurstEffect D_002F16A8;
extern BurstEffect D_002F17E8;
extern BurstEffect D_002F1928;
extern PuffEffect D_002F1A68;
extern BeamEffect D_002F1B80;
extern BeamEffect D_002F1CD0;
extern BeamEffect D_002F1E20;
extern BeamEffect D_002F1F70;
extern BeamEffect D_002F20C0;
extern BeamEffect D_002F2210;
extern BeamEffect D_002F2360;

extern void *memset(void *out, int value, unsigned int size);
extern float powf(float x, float y);

static __inline__ void SetIdentity(Quat *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

void func_116028(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        SetIdentity(&D_002F0B58);
        D_002F0B68 = (BurstEffect){
            duration_000: 0.25f,
            sprite_rate_004: 4.0f,
            sprite_radius_min_008: 0.6f,
            sprite_radius_max_00C: 1.0f,
            sprite_size_min_010: 1.0f,
            sprite_size_max_014: 2.0f,
            sprite_life_min_018: 30.0f,
            sprite_life_max_01C: 45.0f,
            sprite_speed_min_020: 0.40000004f,
            sprite_speed_max_024: 0.6f,
            sprite_bright_min_028: 0.8f,
            sprite_bright_max_02C: 1.0f,
            sprite_pull_030: 0.005555556f,
            sprite_color_034: 0xC0FFFFFF,
            sprite_wind_growth_038: 1.0f,
            streak_rate_044: 6.0000005f,
            streak_radius_min_048: 1.0f,
            streak_radius_max_04C: 1.5f,
            streak_size_min_050: 1.2f,
            streak_size_max_054: 1.6f,
            streak_life_min_058: 10.0f,
            streak_life_max_05C: 13.0f,
            streak_speed_min_060: 1.5000001f,
            streak_speed_max_064: 2.5000002f,
            streak_bright_min_068: 0.6f,
            streak_bright_max_06C: 0.8f,
            streak_stretch_074: 2.0f,
            streak_color_078: 0xFFAAAAAA,
            streak_wind_growth_07C: 1.0f,
            smoke_rate_088: 4.0f,
            smoke_radius_max_090: 0.4f,
            smoke_scale_094: 1.0f,
            smoke_size_min_098: 1.5f,
            smoke_size_max_09C: 3.0f,
            smoke_life_min_0A0: 35.0f,
            smoke_life_max_0A4: 75.0f,
            smoke_speed_min_0A8: 2.0f,
            smoke_speed_max_0AC: 6.0000005f,
            smoke_base_0B0: 0.1f,
            smoke_ambient_0B4: 0.3f,
            smoke_shade_0B8: 0.1f,
            smoke_diffuse_0BC: 0.7f,
            smoke_color_0C0: 0x00FFFFFF,
            smoke_axis_0C4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0D0: 0.004444445f,
            smoke_drag_0D4: powf(0.45f, 1.0f),
            smoke_fire_start_0D8: 1.0f,
            smoke_fire_end_0DC: 3.0f,
            smoke_soot_start_0E0: 1.5f,
            smoke_soot_end_0E4: 3.0f,
            smoke_fade_rate_0E8: 1.5f,
            smoke_wind_growth_0EC: 1.25f,
            flash_life_0F8: 8.1f,
            flash_size_start_0FC: 10.0f,
            flash_size_end_100: 30.0f,
            flash_color_start_104: 0xFFAAAAAA,
            flash_color_end_108: 0xFF000000,
            flash_fade_time_110: 3.0f
        };
        D_002F0CA8 = (BurstEffect){
            duration_000: 1.0f,
            sprite_rate_004: 0.75000006f,
            sprite_radius_min_008: 2.0f,
            sprite_radius_max_00C: 3.0f,
            sprite_size_min_010: 3.0f,
            sprite_size_max_014: 5.0f,
            sprite_life_min_018: 60.0f,
            sprite_life_max_01C: 85.0f,
            sprite_speed_min_020: 0.40000004f,
            sprite_speed_max_024: 0.6f,
            sprite_bright_min_028: 0.8f,
            sprite_bright_max_02C: 1.0f,
            sprite_pull_030: 0.002777778f,
            sprite_color_034: 0xE0FFFFFF,
            sprite_wind_growth_038: 1.5f,
            streak_rate_044: 1.0f,
            streak_radius_min_048: 3.0f,
            streak_radius_max_04C: 4.0f,
            streak_size_min_050: 2.4f,
            streak_size_max_054: 3.2f,
            streak_life_min_058: 25.0f,
            streak_life_max_05C: 35.0f,
            streak_speed_min_060: 1.0f,
            streak_speed_max_064: 2.0f,
            streak_bright_min_068: 0.6f,
            streak_bright_max_06C: 0.8f,
            streak_stretch_074: 3.0f,
            streak_color_078: 0xFF888888,
            streak_wind_growth_07C: 1.5f,
            smoke_rate_088: 2.0f,
            smoke_radius_max_090: 0.8f,
            smoke_scale_094: 1.0f,
            smoke_size_min_098: 2.0f,
            smoke_size_max_09C: 6.0f,
            smoke_life_min_0A0: 70.0f,
            smoke_life_max_0A4: 140.0f,
            smoke_speed_min_0A8: 6.0000005f,
            smoke_speed_max_0AC: 15.000001f,
            smoke_base_0B0: 0.1f,
            smoke_ambient_0B4: 0.5f,
            smoke_shade_0B8: 0.1f,
            smoke_diffuse_0BC: 0.7f,
            smoke_color_0C0: 0x00FFFFFF,
            smoke_axis_0C4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0D0: 0.008888801f,
            smoke_drag_0D4: powf(0.45f, 1.0f),
            smoke_fire_start_0D8: 1.0f,
            smoke_fire_end_0DC: 2.0f,
            smoke_soot_start_0E0: 1.5f,
            smoke_soot_end_0E4: 4.0f,
            smoke_fade_rate_0E8: 1.5f,
            smoke_wind_growth_0EC: 2.0f,
            flash_life_0F8: 15.1f,
            flash_size_start_0FC: 80.0f,
            flash_size_end_100: 10.0f,
            flash_color_start_104: 0xFF111111,
            flash_color_end_108: 0xFF777777
        };
        D_002F0DE8 = (BurstEffect){
            duration_000: 0.25f,
            sprite_rate_004: 13.000001f,
            sprite_radius_min_008: 0.4f,
            sprite_radius_max_00C: 0.5f,
            sprite_size_min_010: 0.3f,
            sprite_size_max_014: 0.4f,
            sprite_life_min_018: 25.0f,
            sprite_life_max_01C: 35.0f,
            sprite_speed_min_020: 0.18750001f,
            sprite_speed_max_024: 0.37500003f,
            sprite_bright_min_028: 0.8f,
            sprite_bright_max_02C: 1.0f,
            sprite_pull_030: 0.005555556f,
            sprite_color_034: 0xC0FFFFFF,
            sprite_wind_growth_038: 0.5f,
            streak_rate_044: 5.3f,
            streak_radius_min_048: 0.4f,
            streak_radius_max_04C: 0.5f,
            streak_size_min_050: 0.2f,
            streak_size_max_054: 0.3f,
            streak_life_min_058: 7.0f,
            streak_life_max_05C: 8.0f,
            streak_speed_min_060: 0.6700001f,
            streak_speed_max_064: 1.0f,
            streak_bright_min_068: 0.6f,
            streak_bright_max_06C: 0.8f,
            streak_stretch_074: 1.0f,
            streak_color_078: 0xFFFFFFFF,
            streak_wind_growth_07C: 1.0f,
            smoke_rate_088: 5.0000005f,
            smoke_radius_max_090: 0.1f,
            smoke_scale_094: 1.0f,
            smoke_size_min_098: 1.1f,
            smoke_size_max_09C: 1.4f,
            smoke_life_min_0A0: 30.0f,
            smoke_life_max_0A4: 51.0f,
            smoke_speed_min_0A8: 0.37500003f,
            smoke_speed_max_0AC: 1.6000001f,
            smoke_base_0B0: 0.1f,
            smoke_ambient_0B4: 0.4f,
            smoke_shade_0B8: 0.1f,
            smoke_diffuse_0BC: 0.5f,
            smoke_color_0C0: 0x00FFFFFF,
            smoke_axis_0C4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0D0: 0.004444445f,
            smoke_drag_0D4: powf(0.65f, 1.0f),
            smoke_fire_start_0D8: 1.5f,
            smoke_fire_end_0DC: 1.0f,
            smoke_soot_start_0E0: 1.5f,
            smoke_soot_end_0E4: 2.5f,
            smoke_fade_rate_0E8: 3.0f,
            smoke_wind_growth_0EC: 0.75f,
            flash_life_0F8: 8.0f,
            flash_size_start_0FC: 5.0f,
            flash_size_end_100: 12.0f,
            flash_color_start_104: 0xFFFFFFFF,
            flash_color_end_108: 0xFF000000
        };
        D_002F0F28 = (BurstEffect){
            duration_000: 0.25f,
            sprite_rate_004: 8.0f,
            sprite_radius_min_008: 0.4f,
            sprite_radius_max_00C: 0.5f,
            sprite_size_min_010: 0.6f,
            sprite_size_max_014: 0.8f,
            sprite_life_min_018: 25.0f,
            sprite_life_max_01C: 35.0f,
            sprite_speed_min_020: 0.18750001f,
            sprite_speed_max_024: 0.37500003f,
            sprite_bright_min_028: 0.8f,
            sprite_bright_max_02C: 1.0f,
            sprite_pull_030: 0.005555556f,
            sprite_color_034: 0xC0FFFFFF,
            sprite_wind_growth_038: 0.25f,
            streak_rate_044: 5.3f,
            streak_radius_min_048: 0.4f,
            streak_radius_max_04C: 0.5f,
            streak_size_min_050: 0.4f,
            streak_size_max_054: 0.6f,
            streak_life_min_058: 7.0f,
            streak_life_max_05C: 8.0f,
            streak_speed_min_060: 0.6700001f,
            streak_speed_max_064: 1.0f,
            streak_bright_min_068: 0.6f,
            streak_bright_max_06C: 0.8f,
            streak_stretch_074: 2.0f,
            streak_color_078: 0xFFFFFFFF,
            smoke_rate_088: 3.0000002f,
            smoke_radius_max_090: 0.1f,
            smoke_scale_094: 1.0f,
            smoke_size_min_098: 1.1f,
            smoke_size_max_09C: 1.4f,
            smoke_life_min_0A0: 30.0f,
            smoke_life_max_0A4: 51.0f,
            smoke_speed_min_0A8: 0.37500003f,
            smoke_speed_max_0AC: 0.8000001f,
            smoke_base_0B0: 0.1f,
            smoke_ambient_0B4: 0.4f,
            smoke_shade_0B8: 0.1f,
            smoke_diffuse_0BC: 0.5f,
            smoke_color_0C0: 0x00FFFFFF,
            smoke_axis_0C4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0D0: 0.004444445f,
            smoke_drag_0D4: powf(0.65f, 1.0f),
            smoke_fire_start_0D8: 1.5f,
            smoke_fire_end_0DC: 1.0f,
            smoke_soot_start_0E0: 1.5f,
            smoke_soot_end_0E4: 2.5f,
            smoke_fade_rate_0E8: 3.0f,
            smoke_wind_growth_0EC: 0.25f,
            flash_life_0F8: 8.0f,
            flash_size_start_0FC: 5.0f,
            flash_size_end_100: 12.0f,
            flash_color_start_104: 0xFFFFFFFF,
            flash_color_end_108: 0xFF000000
        };
        D_002F1068 = (BurstEffect){
            duration_000: 0.25f,
            sprite_rate_004: 10.000001f,
            sprite_radius_min_008: 0.6f,
            sprite_radius_max_00C: 0.8f,
            sprite_size_min_010: 0.4f,
            sprite_size_max_014: 0.6f,
            sprite_life_min_018: 25.0f,
            sprite_life_max_01C: 35.0f,
            sprite_speed_min_020: 0.25f,
            sprite_speed_max_024: 0.5f,
            sprite_bright_min_028: 0.8f,
            sprite_bright_max_02C: 1.0f,
            sprite_pull_030: 0.005555556f,
            sprite_color_034: 0xC0FFFFFF,
            sprite_wind_growth_038: 0.5f,
            streak_rate_044: 8.0f,
            streak_radius_min_048: 0.6f,
            streak_radius_max_04C: 0.8f,
            streak_size_min_050: 0.3f,
            streak_size_max_054: 0.4f,
            streak_life_min_058: 6.0f,
            streak_life_max_05C: 7.0f,
            streak_speed_min_060: 0.8000001f,
            streak_speed_max_064: 1.0f,
            streak_bright_min_068: 0.6f,
            streak_bright_max_06C: 0.8f,
            streak_stretch_074: 1.0f,
            streak_color_078: 0xFFFFFFFF,
            streak_wind_growth_07C: 1.0f,
            smoke_rate_088: 5.0000005f,
            smoke_radius_max_090: 0.1f,
            smoke_scale_094: 1.0f,
            smoke_size_min_098: 2.0f,
            smoke_size_max_09C: 3.0f,
            smoke_life_min_0A0: 30.0f,
            smoke_life_max_0A4: 51.0f,
            smoke_speed_min_0A8: 0.5f,
            smoke_speed_max_0AC: 2.1f,
            smoke_base_0B0: 0.5f,
            smoke_ambient_0B4: 0.8f,
            smoke_shade_0B8: 0.1f,
            smoke_diffuse_0BC: 0.5f,
            smoke_color_0C0: 0x00FFFFFF,
            smoke_axis_0C4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0D0: 0.004444445f,
            smoke_drag_0D4: powf(0.65f, 1.0f),
            smoke_fire_start_0D8: 1.5f,
            smoke_fire_end_0DC: 1.0f,
            smoke_soot_start_0E0: 1.0f,
            smoke_soot_end_0E4: 2.5f,
            smoke_fade_rate_0E8: 1.0f,
            smoke_wind_growth_0EC: 0.75f,
            flash_life_0F8: 8.0f,
            flash_size_start_0FC: 5.0f,
            flash_size_end_100: 15.0f,
            flash_color_start_104: 0xFFFFFFFF,
            flash_color_end_108: 0xFF000000
        };
        D_002F11A8 = (BurstEffect){
            duration_000: 0.15f,
            sprite_rate_004: 10.000001f,
            sprite_radius_min_008: 0.4f,
            sprite_radius_max_00C: 0.5f,
            sprite_size_min_010: 0.8f,
            sprite_size_max_014: 1.0f,
            sprite_life_min_018: 25.0f,
            sprite_life_max_01C: 35.0f,
            sprite_speed_min_020: 0.37500003f,
            sprite_speed_max_024: 0.75000006f,
            sprite_bright_min_028: 0.8f,
            sprite_bright_max_02C: 1.0f,
            sprite_pull_030: 0.005555556f,
            sprite_color_034: 0xC0FFFFFF,
            sprite_wind_growth_038: 0.25f,
            streak_rate_044: 20.000002f,
            streak_radius_min_048: 0.4f,
            streak_radius_max_04C: 0.5f,
            streak_size_min_050: 0.5f,
            streak_size_max_054: 0.7f,
            streak_life_min_058: 5.0f,
            streak_life_max_05C: 7.0f,
            streak_speed_min_060: 1.0f,
            streak_speed_max_064: 1.5000001f,
            streak_bright_min_068: 0.6f,
            streak_bright_max_06C: 0.8f,
            streak_stretch_074: 2.0f,
            streak_color_078: 0xFFFFFFFF,
            smoke_rate_088: 3.0000002f,
            smoke_radius_max_090: 0.1f,
            smoke_scale_094: 1.0f,
            smoke_size_min_098: 1.5f,
            smoke_size_max_09C: 2.0f,
            smoke_life_min_0A0: 30.0f,
            smoke_life_max_0A4: 51.0f,
            smoke_speed_min_0A8: 0.37500003f,
            smoke_speed_max_0AC: 0.8000001f,
            smoke_base_0B0: 0.5f,
            smoke_ambient_0B4: 0.8f,
            smoke_shade_0B8: 0.1f,
            smoke_diffuse_0BC: 0.5f,
            smoke_color_0C0: 0x00FFFFFF,
            smoke_axis_0C4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0D0: 0.004444445f,
            smoke_drag_0D4: powf(0.65f, 1.0f),
            smoke_fire_start_0D8: 1.5f,
            smoke_fire_end_0DC: 1.0f,
            smoke_soot_start_0E0: 1.5f,
            smoke_soot_end_0E4: 2.5f,
            smoke_fade_rate_0E8: 3.0f,
            smoke_wind_growth_0EC: 0.25f,
            flash_life_0F8: 8.0f,
            flash_size_start_0FC: 5.0f,
            flash_size_end_100: 15.0f,
            flash_color_start_104: 0xFFFFFFFF,
            flash_color_end_108: 0xFF000000
        };
        D_002F12E8 = (BurstEffect){
            duration_000: 0.25f,
            sprite_rate_004: 6.0000005f,
            sprite_radius_min_008: 0.4f,
            sprite_radius_max_00C: 0.5f,
            sprite_size_min_010: 0.7f,
            sprite_size_max_014: 0.9f,
            sprite_life_min_018: 25.0f,
            sprite_life_max_01C: 35.0f,
            sprite_speed_min_020: 0.25f,
            sprite_speed_max_024: 0.5f,
            sprite_bright_min_028: 0.8f,
            sprite_bright_max_02C: 1.0f,
            sprite_pull_030: 0.005555556f,
            sprite_color_034: 0xC0AAAAAA,
            sprite_wind_start_03C: 1.0f,
            streak_rate_044: 5.3f,
            streak_radius_min_048: 0.4f,
            streak_radius_max_04C: 0.5f,
            streak_size_min_050: 0.7f,
            streak_size_max_054: 0.9f,
            streak_life_min_058: 8.0f,
            streak_life_max_05C: 10.0f,
            streak_speed_min_060: 1.5000001f,
            streak_speed_max_064: 2.25f,
            streak_bright_min_068: 0.6f,
            streak_bright_max_06C: 0.8f,
            streak_stretch_074: 1.5f,
            streak_color_078: 0xFF999999,
            streak_wind_start_080: 1.0f,
            smoke_rate_088: 5.0000005f,
            smoke_radius_max_090: 0.1f,
            smoke_scale_094: 1.0f,
            smoke_size_min_098: 1.4f,
            smoke_size_max_09C: 1.8f,
            smoke_life_min_0A0: 40.0f,
            smoke_life_max_0A4: 60.0f,
            smoke_speed_min_0A8: 1.4000001f,
            smoke_speed_max_0AC: 2.8000002f,
            smoke_base_0B0: 0.2f,
            smoke_ambient_0B4: 0.5f,
            smoke_shade_0B8: 0.1f,
            smoke_diffuse_0BC: 0.5f,
            smoke_color_0C0: 0x00FFFFFF,
            smoke_axis_0C4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0D0: 0.004444445f,
            smoke_drag_0D4: powf(0.65f, 1.0f),
            smoke_fire_start_0D8: 4.0f,
            smoke_fire_end_0DC: 2.0f,
            smoke_soot_start_0E0: 2.0f,
            smoke_soot_end_0E4: 4.0f,
            smoke_fade_rate_0E8: 2.0f,
            smoke_wind_growth_0EC: 2.0f,
            smoke_wind_start_0F0: 0.5f,
            flash_life_0F8: 8.0f,
            flash_size_start_0FC: 6.0f,
            flash_size_end_100: 14.0f,
            flash_color_start_104: 0xFFFFFFFF,
            flash_color_end_108: 0xFF000000
        };
        D_002F1428 = (BurstEffect){
            duration_000: 0.05f,
            sprite_rate_004: 0.01f,
            sprite_radius_max_00C: 0.1f,
            sprite_size_min_010: 0.4f,
            sprite_size_max_014: 0.6f,
            sprite_life_min_018: 20.0f,
            sprite_life_max_01C: 25.0f,
            sprite_speed_min_020: 0.18750001f,
            sprite_speed_max_024: 0.37500003f,
            sprite_bright_min_028: 0.8f,
            sprite_bright_max_02C: 1.0f,
            sprite_pull_030: 0.005555556f,
            sprite_color_034: 0xC0AAAAAA,
            streak_rate_044: 100.00001f,
            streak_radius_max_04C: 0.1f,
            streak_size_min_050: 0.1f,
            streak_size_max_054: 0.15f,
            streak_life_min_058: 7.0f,
            streak_life_max_05C: 8.0f,
            streak_speed_min_060: 0.5f,
            streak_speed_max_064: 0.75000006f,
            streak_bright_min_068: 0.6f,
            streak_bright_max_06C: 0.8f,
            streak_stretch_074: 0.75f,
            streak_color_078: 0xFF999999,
            smoke_rate_088: 0.01f,
            smoke_radius_max_090: 0.1f,
            smoke_scale_094: 1.0f,
            smoke_size_min_098: 0.7f,
            smoke_size_max_09C: 0.9f,
            smoke_life_min_0A0: 30.0f,
            smoke_life_max_0A4: 51.0f,
            smoke_speed_min_0A8: 0.3f,
            smoke_speed_max_0AC: 0.6f,
            smoke_base_0B0: 0.1f,
            smoke_ambient_0B4: 0.4f,
            smoke_shade_0B8: 0.1f,
            smoke_diffuse_0BC: 0.5f,
            smoke_color_0C0: 0x00FFFFFF,
            smoke_axis_0C4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0D0: 0.004444445f,
            smoke_drag_0D4: powf(0.65f, 1.0f),
            smoke_fire_start_0D8: 1.5f,
            smoke_fire_end_0DC: 1.0f,
            smoke_soot_start_0E0: 1.5f,
            smoke_soot_end_0E4: 2.5f,
            smoke_fade_rate_0E8: 3.0f,
            flash_life_0F8: 6.0f,
            flash_size_start_0FC: 3.0f,
            flash_size_end_100: 8.0f,
            flash_color_start_104: 0xFFFFFFFF,
            flash_color_end_108: 0xFF000000
        };
        D_002F1568 = (BurstEffect){
            duration_000: 0.3f,
            sprite_rate_004: 8.0f,
            sprite_radius_min_008: 0.4f,
            sprite_radius_max_00C: 0.5f,
            sprite_size_min_010: 0.4f,
            sprite_size_max_014: 0.6f,
            sprite_life_min_018: 25.0f,
            sprite_life_max_01C: 35.0f,
            sprite_speed_min_020: 0.28f,
            sprite_speed_max_024: 0.56f,
            sprite_bright_min_028: 0.8f,
            sprite_bright_max_02C: 1.0f,
            sprite_pull_030: 0.0033333339f,
            sprite_color_034: 0xFFFFFFFF,
            sprite_wind_growth_038: 0.25f,
            streak_rate_044: 5.3f,
            streak_radius_min_048: 0.4f,
            streak_radius_max_04C: 0.5f,
            streak_size_min_050: 0.2f,
            streak_size_max_054: 0.3f,
            streak_life_min_058: 8.0f,
            streak_life_max_05C: 11.0f,
            streak_speed_min_060: 0.6700001f,
            streak_speed_max_064: 1.0f,
            streak_bright_min_068: 0.6f,
            streak_bright_max_06C: 0.8f,
            streak_stretch_074: 1.0f,
            streak_color_078: 0xFFFFFFFF,
            streak_wind_growth_07C: 0.25f,
            smoke_rate_088: 3.0000002f,
            smoke_radius_max_090: 0.1f,
            smoke_scale_094: 1.0f,
            smoke_size_min_098: 1.1f,
            smoke_size_max_09C: 1.4f,
            smoke_life_min_0A0: 30.0f,
            smoke_life_max_0A4: 51.0f,
            smoke_speed_min_0A8: 0.37500003f,
            smoke_speed_max_0AC: 1.6000001f,
            smoke_base_0B0: 0.8f,
            smoke_ambient_0B4: 0.2f,
            smoke_shade_0B8: 0.2f,
            smoke_diffuse_0BC: 0.5f,
            smoke_color_0C0: 0x00FFFFFF,
            smoke_axis_0C4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0D0: 0.0022222225f,
            smoke_drag_0D4: powf(0.55f, 1.0f),
            smoke_fire_start_0D8: 1.5f,
            smoke_fire_end_0DC: 1.0f,
            smoke_soot_start_0E0: 1.5f,
            smoke_soot_end_0E4: 2.5f,
            smoke_fade_rate_0E8: 2.0f,
            smoke_wind_growth_0EC: 1.0f,
            flash_life_0F8: 3.0f,
            flash_size_start_0FC: 9.0f,
            flash_size_end_100: 15.0f,
            flash_color_start_104: 0xFFFFFFFF,
            flash_color_end_108: 0xFF000000,
            flash_fade_time_110: 1.0f
        };
        D_002F16A8 = (BurstEffect){
            duration_000: 0.1f,
            sprite_rate_004: 25.000002f,
            sprite_radius_min_008: 0.4f,
            sprite_radius_max_00C: 0.5f,
            sprite_size_min_010: 1.9f,
            sprite_size_max_014: 2.5f,
            sprite_life_min_018: 35.0f,
            sprite_life_max_01C: 50.0f,
            sprite_speed_min_020: 0.3f,
            sprite_speed_max_024: 0.45000002f,
            sprite_bright_min_028: 0.8f,
            sprite_bright_max_02C: 1.0f,
            sprite_color_034: 0xAAFFFFFF,
            streak_rate_044: 50.000004f,
            streak_radius_min_048: 0.4f,
            streak_radius_max_04C: 0.5f,
            streak_size_min_050: 0.9f,
            streak_size_max_054: 1.2f,
            streak_life_min_058: 8.0f,
            streak_life_max_05C: 12.0f,
            streak_speed_min_060: 1.2500001f,
            streak_speed_max_064: 1.7500001f,
            streak_bright_min_068: 0.6f,
            streak_bright_max_06C: 0.8f,
            streak_stretch_074: 1.5f,
            streak_color_078: 0xFFFFFFFF,
            smoke_rate_088: 30.000002f,
            smoke_radius_min_08C: 0.1f,
            smoke_radius_max_090: 0.3f,
            smoke_scale_094: 1.0f,
            smoke_size_min_098: 2.0f,
            smoke_size_max_09C: 4.0f,
            smoke_life_min_0A0: 30.0f,
            smoke_life_max_0A4: 45.0f,
            smoke_speed_min_0A8: 1.5000001f,
            smoke_speed_max_0AC: 2.0f,
            smoke_base_0B0: 0.6f,
            smoke_ambient_0B4: 0.1f,
            smoke_shade_0B8: 0.1f,
            smoke_diffuse_0BC: 0.5f,
            smoke_color_0C0: 0x00FFFFFF,
            smoke_axis_0C4: {0.0f, -1.0f, 0.0f},
            smoke_drag_0D4: powf(0.65f, 1.0f),
            smoke_fire_start_0D8: 1.5f,
            smoke_fire_end_0DC: 1.0f,
            smoke_soot_start_0E0: 1.5f,
            smoke_soot_end_0E4: 2.5f,
            smoke_fade_rate_0E8: 1.0f,
            flash_life_0F8: 6.0f,
            flash_size_start_0FC: 5.0f,
            flash_size_end_100: 22.0f,
            flash_color_start_104: 0xFFFFFFFF,
            flash_color_end_108: 0xFF000000
        };
        D_002F17E8 = (BurstEffect){
            duration_000: 0.15f,
            sprite_rate_004: 6.0000005f,
            sprite_radius_min_008: 0.1f,
            sprite_radius_max_00C: 0.2f,
            sprite_size_min_010: 0.15f,
            sprite_size_max_014: 0.2f,
            sprite_life_min_018: 25.0f,
            sprite_life_max_01C: 35.0f,
            sprite_speed_min_020: 0.25f,
            sprite_speed_max_024: 0.5f,
            sprite_bright_min_028: 0.8f,
            sprite_bright_max_02C: 1.0f,
            sprite_pull_030: 0.005555556f,
            sprite_color_034: 0xC0FFFFFF,
            sprite_wind_growth_038: 1.0f,
            streak_rate_044: 7.0000005f,
            streak_radius_max_04C: 0.1f,
            streak_size_min_050: 0.15f,
            streak_size_max_054: 0.2f,
            streak_life_min_058: 8.0f,
            streak_life_max_05C: 10.0f,
            streak_speed_min_060: 0.3f,
            streak_speed_max_064: 0.5f,
            streak_bright_min_068: 0.6f,
            streak_bright_max_06C: 0.8f,
            streak_stretch_074: 0.3f,
            streak_color_078: 0xFF999999,
            streak_wind_growth_07C: 1.5f,
            smoke_rate_088: 2.5000002f,
            smoke_radius_max_090: 0.2f,
            smoke_scale_094: 1.0f,
            smoke_size_min_098: 1.2f,
            smoke_size_max_09C: 1.6f,
            smoke_life_min_0A0: 35.0f,
            smoke_life_max_0A4: 50.0f,
            smoke_speed_min_0A8: 1.5000001f,
            smoke_speed_max_0AC: 3.0000002f,
            smoke_base_0B0: 0.2f,
            smoke_ambient_0B4: 0.5f,
            smoke_shade_0B8: 0.1f,
            smoke_diffuse_0BC: 0.5f,
            smoke_color_0C0: 0x00FFFFFF,
            smoke_axis_0C4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0D0: 0.004444445f,
            smoke_drag_0D4: powf(0.35f, 1.0f),
            smoke_fire_start_0D8: 4.0f,
            smoke_fire_end_0DC: 2.0f,
            smoke_soot_start_0E0: 2.0f,
            smoke_soot_end_0E4: 4.0f,
            smoke_fade_rate_0E8: 2.0f,
            smoke_wind_growth_0EC: 1.0f,
            flash_life_0F8: 8.0f,
            flash_size_start_0FC: 5.0f,
            flash_size_end_100: 11.0f,
            flash_color_start_104: 0xFFFFFFFF,
            flash_color_end_108: 0xFF000000
        };
        D_002F1928 = (BurstEffect){
            duration_000: 0.15f,
            sprite_rate_004: 2.0f,
            sprite_radius_max_00C: 0.2f,
            sprite_size_min_010: 0.25f,
            sprite_size_max_014: 1.0f,
            sprite_life_min_018: 30.0f,
            sprite_life_max_01C: 45.0f,
            sprite_speed_min_020: 0.15f,
            sprite_speed_max_024: 0.20000002f,
            sprite_bright_min_028: 0.8f,
            sprite_bright_max_02C: 1.0f,
            sprite_pull_030: 0.005555556f,
            sprite_color_034: 0xC0FFFFFF,
            sprite_wind_growth_038: 1.0f,
            streak_rate_044: 2.0f,
            streak_radius_max_04C: 0.2f,
            streak_size_min_050: 0.3f,
            streak_size_max_054: 0.4f,
            streak_life_min_058: 8.0f,
            streak_life_max_05C: 11.0f,
            streak_speed_min_060: 0.25f,
            streak_speed_max_064: 0.5f,
            streak_bright_min_068: 0.6f,
            streak_bright_max_06C: 0.8f,
            streak_stretch_074: 1.5f,
            streak_color_078: 0xFFAAAAAA,
            streak_wind_growth_07C: 1.5f,
            smoke_rate_088: 4.0f,
            smoke_radius_max_090: 0.2f,
            smoke_scale_094: 1.0f,
            smoke_size_min_098: 0.6f,
            smoke_size_max_09C: 1.0f,
            smoke_life_min_0A0: 20.0f,
            smoke_life_max_0A4: 40.0f,
            smoke_speed_min_0A8: 0.5f,
            smoke_speed_max_0AC: 1.5000001f,
            smoke_base_0B0: 0.1f,
            smoke_ambient_0B4: 0.3f,
            smoke_shade_0B8: 0.1f,
            smoke_diffuse_0BC: 0.7f,
            smoke_color_0C0: 0x00FFFFFF,
            smoke_axis_0C4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0D0: 0.004444445f,
            smoke_drag_0D4: powf(0.55f, 1.0f),
            smoke_fire_start_0D8: 1.25f,
            smoke_fire_end_0DC: 0.4f,
            smoke_soot_start_0E0: 1.5f,
            smoke_soot_end_0E4: 3.0f,
            smoke_fade_rate_0E8: 1.0f,
            smoke_wind_growth_0EC: 1.0f,
            flash_life_0F8: 5.0f,
            flash_size_start_0FC: 0.5f,
            flash_size_end_100: 4.0f,
            flash_color_start_104: 0xFFAAAAAA,
            flash_color_end_108: 0xFF000000,
            flash_fade_time_110: 1.0f
        };
        D_002F1A68 = (PuffEffect){
            duration_000: 0.1f,
            sprite_rate_004: 0.6666667f,
            sprite_radius_min_008: 0.15f,
            sprite_radius_max_00C: 0.2f,
            sprite_size_min_010: 0.15f,
            sprite_size_max_014: 0.25f,
            sprite_life_min_018: 27.0f,
            sprite_life_max_01C: 36.0f,
            sprite_speed_min_020: 0.25f,
            sprite_speed_max_024: 0.33333334f,
            sprite_bright_min_028: 0.8f,
            sprite_bright_max_02C: 1.0f,
            sprite_pull_030: 0.005555556f,
            sprite_color_034: 0xC0C0D0FF,
            sprite_wind_growth_038: 0.75f,
            streak_rate_044: 0.5f,
            streak_radius_min_048: 0.5f,
            streak_radius_max_04C: 0.5f,
            streak_size_min_050: 0.08f,
            streak_size_max_054: 0.12f,
            streak_life_min_058: 10.2f,
            streak_life_max_05C: 15.0f,
            streak_speed_min_060: 0.23333335f,
            streak_speed_max_064: 0.33333334f,
            streak_bright_min_068: 0.7f,
            streak_bright_max_06C: 0.9f,
            streak_stretch_074: 0.5f,
            streak_color_078: 0xFFC0C0FF,
            streak_wind_growth_07C: 1.25f,
            smoke_rate_088: 1.0f,
            smoke_radius_max_090: 0.1f,
            smoke_size_min_094: 1.0f,
            smoke_size_max_098: 1.5f,
            smoke_life_min_09C: 15.0f,
            smoke_life_max_0A0: 30.0f,
            smoke_speed_min_0A4: 0.5f,
            smoke_speed_max_0A8: 2.1333334f,
            smoke_color_0AC: 0x00C0C0C0,
            smoke_lift_0B0: 0.004444445f,
            smoke_drag_0B4: powf(0.5f, 1.0f),
            smoke_scale_start_0B8: 0.2f,
            smoke_scale_growth_0BC: 1.0f,
            smoke_fade_rate_0C0: 4.0f,
            smoke_wind_growth_0C4: 2.5f,
            flash_life_0D0: 2.1f,
            flash_size_start_0D4: 1.0f,
            flash_size_end_0D8: 4.0f,
            flash_color_start_0DC: 0xFFA0A0A0,
            flash_color_end_0E0: 0xFF000000
        };
        D_002F1B80 = (BeamEffect){
            range_000: 0.1f,
            sprite_rate_004: 1.0f,
            sprite_radius_max_00C: 0.05f,
            sprite_up_min_010: -0.9f,
            sprite_up_max_014: -0.85f,
            sprite_size_min_018: 0.3f,
            sprite_size_max_01C: 0.4f,
            sprite_life_min_020: 20.0f,
            sprite_life_max_024: 25.0f,
            sprite_speed_min_028: 0.125f,
            sprite_speed_max_02C: 0.25f,
            sprite_bright_min_030: 0.8f,
            sprite_bright_max_034: 1.0f,
            sprite_pull_038: 0.011111112f,
            sprite_color_03C: 0xC0FFFFFF,
            sprite_wind_growth_040: 0.25f,
            streak_rate_04C: 2.0f,
            streak_radius_max_054: 0.05f,
            streak_up_min_058: -0.9f,
            streak_up_max_05C: -0.85f,
            streak_size_min_060: 0.2f,
            streak_size_max_064: 0.3f,
            streak_life_min_068: 5.0f,
            streak_life_max_06C: 7.0f,
            streak_speed_min_070: 1.0f,
            streak_speed_max_074: 1.5000001f,
            streak_bright_min_078: 0.6f,
            streak_bright_max_07C: 0.8f,
            streak_stretch_084: 0.75f,
            streak_color_088: 0xFFFFFFFF,
            smoke_rate_098: 3.0f,
            smoke_radius_max_0A0: 0.05f,
            smoke_scale_0A4: 1.0f,
            smoke_size_min_0A8: 0.5f,
            smoke_size_max_0AC: 0.8f,
            smoke_life_min_0B0: 30.0f,
            smoke_life_max_0B4: 40.0f,
            smoke_speed_min_0B8: 0.25f,
            smoke_speed_max_0BC: 0.5f,
            smoke_base_0C0: 0.3f,
            smoke_ambient_0C4: 0.5f,
            smoke_shade_0C8: 0.1f,
            smoke_diffuse_0CC: 0.5f,
            smoke_color_0D0: 0x00FFFFFF,
            smoke_axis_0D4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0E0: 0.004444445f,
            smoke_drag_0E4: powf(0.35f, 1.0f),
            smoke_fire_start_0E8: 1.0f,
            smoke_fire_end_0EC: 2.0f,
            smoke_soot_start_0F0: 1.0f,
            smoke_soot_end_0F4: 3.0f,
            smoke_fade_rate_0F8: 1.5f,
            smoke_wind_growth_0FC: 0.25f,
            flash_life_108: 2.0f,
            flash_size_start_10C: 1.0f,
            flash_size_end_110: 0.5f,
            flash_color_start_114: 0xFFFFFFFF,
            flash_color_end_118: 0xFF000000
        };
        D_002F1CD0 = (BeamEffect){
            range_000: 0.2f,
            sprite_rate_004: 1.0f,
            sprite_radius_min_008: 0.1f,
            sprite_radius_max_00C: 0.2f,
            sprite_up_min_010: -0.9f,
            sprite_up_max_014: -0.85f,
            sprite_size_min_018: 0.5f,
            sprite_size_max_01C: 0.7f,
            sprite_life_min_020: 20.0f,
            sprite_life_max_024: 30.0f,
            sprite_speed_min_028: 0.125f,
            sprite_speed_max_02C: 0.25f,
            sprite_bright_min_030: 0.8f,
            sprite_bright_max_034: 1.0f,
            sprite_pull_038: 0.005555556f,
            sprite_color_03C: 0xC0FFFFFF,
            sprite_wind_growth_040: 0.25f,
            streak_rate_04C: 6.0f,
            streak_radius_min_050: 0.1f,
            streak_radius_max_054: 0.2f,
            streak_up_min_058: -0.9f,
            streak_up_max_05C: -0.85f,
            streak_size_min_060: 0.3f,
            streak_size_max_064: 0.45f,
            streak_life_min_068: 4.0f,
            streak_life_max_06C: 6.0f,
            streak_speed_min_070: 1.0f,
            streak_speed_max_074: 1.5000001f,
            streak_bright_min_078: 0.6f,
            streak_bright_max_07C: 0.8f,
            streak_stretch_084: 0.75f,
            streak_color_088: 0xFFFFFFFF,
            smoke_rate_098: 2.0f,
            smoke_radius_max_0A0: 0.1f,
            smoke_scale_0A4: 1.0f,
            smoke_size_min_0A8: 1.0f,
            smoke_size_max_0AC: 1.6f,
            smoke_life_min_0B0: 45.0f,
            smoke_life_max_0B4: 60.0f,
            smoke_speed_min_0B8: 0.5f,
            smoke_speed_max_0BC: 1.0f,
            smoke_base_0C0: 0.5f,
            smoke_ambient_0C4: 0.8f,
            smoke_shade_0C8: 0.1f,
            smoke_diffuse_0CC: 0.5f,
            smoke_color_0D0: 0x00FFFFFF,
            smoke_axis_0D4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0E0: -0.022222225f,
            smoke_drag_0E4: powf(0.4f, 1.0f),
            smoke_fire_start_0E8: 1.5f,
            smoke_fire_end_0EC: 1.0f,
            smoke_soot_start_0F0: 3.0f,
            smoke_soot_end_0F4: 1.0f,
            smoke_fade_rate_0F8: 1.0f,
            smoke_wind_growth_0FC: 0.25f,
            flash_life_108: 2.0f,
            flash_size_start_10C: 1.0f,
            flash_size_end_110: 0.5f,
            flash_color_start_114: 0xFFFFFFFF,
            flash_color_end_118: 0xFF000000
        };
        D_002F1E20 = (BeamEffect){
            range_000: 0.1f,
            sprite_rate_004: 0.25f,
            sprite_radius_max_00C: 0.05f,
            sprite_up_min_010: -0.9f,
            sprite_up_max_014: -0.85f,
            sprite_size_min_018: 0.4f,
            sprite_size_max_01C: 0.5f,
            sprite_life_min_020: 15.0f,
            sprite_life_max_024: 20.0f,
            sprite_speed_min_028: 0.125f,
            sprite_speed_max_02C: 0.25f,
            sprite_bright_min_030: 0.8f,
            sprite_bright_max_034: 1.0f,
            sprite_pull_038: 0.011111112f,
            sprite_color_03C: 0xC0AAAAAA,
            sprite_wind_start_044: 1.0f,
            streak_rate_04C: 2.0f,
            streak_radius_max_054: 0.05f,
            streak_up_min_058: -0.9f,
            streak_up_max_05C: -0.85f,
            streak_size_min_060: 0.3f,
            streak_size_max_064: 0.4f,
            streak_life_min_068: 5.0f,
            streak_life_max_06C: 6.0f,
            streak_speed_min_070: 0.5f,
            streak_speed_max_074: 0.8000001f,
            streak_bright_min_078: 0.6f,
            streak_bright_max_07C: 0.8f,
            streak_stretch_084: 1.0f,
            streak_color_088: 0xFF999999,
            streak_wind_start_090: 1.0f,
            smoke_rate_098: 1.5f,
            smoke_radius_max_0A0: 0.05f,
            smoke_scale_0A4: 1.0f,
            smoke_size_min_0A8: 0.5f,
            smoke_size_max_0AC: 0.8f,
            smoke_life_min_0B0: 15.0f,
            smoke_life_max_0B4: 25.0f,
            smoke_speed_min_0B8: 0.25f,
            smoke_speed_max_0BC: 0.5f,
            smoke_base_0C0: 0.3f,
            smoke_ambient_0C4: 0.5f,
            smoke_shade_0C8: 0.1f,
            smoke_diffuse_0CC: 0.5f,
            smoke_color_0D0: 0x00FFFFFF,
            smoke_axis_0D4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0E0: 0.004444445f,
            smoke_drag_0E4: powf(0.35f, 1.0f),
            smoke_fire_start_0E8: 2.5f,
            smoke_fire_end_0EC: 4.0f,
            smoke_soot_start_0F0: 4.0f,
            smoke_soot_end_0F4: 2.0f,
            smoke_fade_rate_0F8: 3.0f,
            smoke_wind_start_100: 1.0f,
            flash_life_108: 2.0f,
            flash_size_start_10C: 1.0f,
            flash_size_end_110: 0.5f,
            flash_color_start_114: 0xFFFFFFFF,
            flash_color_end_118: 0xFF000000
        };
        D_002F1F70 = (BeamEffect){
            range_000: 0.1f,
            sprite_rate_004: 0.15f,
            sprite_radius_max_00C: 3.0f,
            sprite_up_min_010: -1.0f,
            sprite_up_max_014: 1.0f,
            sprite_size_min_018: 1.0f,
            sprite_size_max_01C: 2.0f,
            sprite_life_min_020: 25.0f,
            sprite_life_max_024: 35.0f,
            sprite_speed_min_028: 0.25f,
            sprite_speed_max_02C: 0.5f,
            sprite_bright_min_030: 0.8f,
            sprite_bright_max_034: 1.0f,
            sprite_pull_038: 0.011000001f,
            sprite_color_03C: 0xC0FFFFFF,
            sprite_wind_growth_040: 0.5f,
            streak_rate_04C: 0.0001f,
            streak_radius_max_054: 0.05f,
            streak_up_min_058: -0.9f,
            streak_up_max_05C: -0.85f,
            streak_size_min_060: 0.2f,
            streak_size_max_064: 0.3f,
            streak_life_min_068: 5.0f,
            streak_life_max_06C: 6.0f,
            streak_speed_min_070: 0.5f,
            streak_speed_max_074: 0.8000001f,
            streak_bright_min_078: 0.6f,
            streak_bright_max_07C: 0.8f,
            streak_stretch_084: 0.5f,
            streak_color_088: 0xFFFFFFFF,
            streak_wind_growth_08C: 0.5f,
            smoke_rate_098: 0.75f,
            smoke_radius_min_09C: 1.0f,
            smoke_radius_max_0A0: 3.0f,
            smoke_scale_0A4: 1.0f,
            smoke_size_min_0A8: 1.5f,
            smoke_size_max_0AC: 3.0f,
            smoke_life_min_0B0: 20.0f,
            smoke_life_max_0B4: 35.0f,
            smoke_speed_min_0B8: 0.5f,
            smoke_speed_max_0BC: 1.0f,
            smoke_base_0C0: 0.3f,
            smoke_ambient_0C4: 0.5f,
            smoke_shade_0C8: 0.1f,
            smoke_diffuse_0CC: 0.5f,
            smoke_color_0D0: 0x00FFFFFF,
            smoke_axis_0D4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0E0: 0.004444445f,
            smoke_drag_0E4: powf(0.45f, 1.0f),
            smoke_fire_start_0E8: 1.0f,
            smoke_fire_end_0EC: 2.5f,
            smoke_soot_start_0F0: 4.0f,
            smoke_soot_end_0F4: 2.0f,
            smoke_fade_rate_0F8: 1.0f,
            smoke_wind_growth_0FC: 0.5f,
            flash_life_108: 1.0f,
            flash_size_start_10C: 0.001f,
            flash_size_end_110: 0.001f,
            flash_color_start_114: 0xFFFFFFFF,
            flash_color_end_118: 0xFF000000
        };
        D_002F20C0 = (BeamEffect){
            range_000: 0.1f,
            sprite_rate_004: 0.25f,
            sprite_radius_min_008: 1.0f,
            sprite_radius_max_00C: 6.0f,
            sprite_up_min_010: -1.0f,
            sprite_up_max_014: 1.0f,
            sprite_size_min_018: 1.5f,
            sprite_size_max_01C: 2.5f,
            sprite_life_min_020: 25.0f,
            sprite_life_max_024: 35.0f,
            sprite_speed_min_028: 0.40000004f,
            sprite_speed_max_02C: 0.6f,
            sprite_bright_min_030: 0.8f,
            sprite_bright_max_034: 1.0f,
            sprite_pull_038: 0.011000001f,
            sprite_color_03C: 0xC0AAAAAA,
            sprite_wind_growth_040: 0.5f,
            streak_rate_04C: 0.0001f,
            streak_radius_max_054: 0.05f,
            streak_up_min_058: -0.9f,
            streak_up_max_05C: -0.85f,
            streak_size_min_060: 0.2f,
            streak_size_max_064: 0.3f,
            streak_life_min_068: 5.0f,
            streak_life_max_06C: 6.0f,
            streak_speed_min_070: 0.5f,
            streak_speed_max_074: 0.8000001f,
            streak_bright_min_078: 0.6f,
            streak_bright_max_07C: 0.8f,
            streak_stretch_084: 0.5f,
            streak_color_088: 0xFFFFFFFF,
            streak_wind_growth_08C: 0.5f,
            smoke_rate_098: 0.5f,
            smoke_radius_min_09C: 2.0f,
            smoke_radius_max_0A0: 6.0f,
            smoke_scale_0A4: 1.0f,
            smoke_size_min_0A8: 2.5f,
            smoke_size_max_0AC: 4.5f,
            smoke_life_min_0B0: 20.0f,
            smoke_life_max_0B4: 35.0f,
            smoke_speed_min_0B8: 1.0f,
            smoke_speed_max_0BC: 2.0f,
            smoke_base_0C0: 0.3f,
            smoke_ambient_0C4: 0.5f,
            smoke_shade_0C8: 0.1f,
            smoke_diffuse_0CC: 0.5f,
            smoke_color_0D0: 0x00FFFFFF,
            smoke_axis_0D4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0E0: 0.004444445f,
            smoke_drag_0E4: powf(0.55f, 1.0f),
            smoke_fire_start_0E8: 1.0f,
            smoke_fire_end_0EC: 4.0f,
            smoke_soot_start_0F0: 4.0f,
            smoke_soot_end_0F4: 1.0f,
            smoke_fade_rate_0F8: 1.0f,
            smoke_wind_growth_0FC: 0.5f,
            flash_life_108: 1.0f,
            flash_size_start_10C: 0.001f,
            flash_size_end_110: 0.001f,
            flash_color_start_114: 0xFFFFFFFF,
            flash_color_end_118: 0xFF000000
        };
        D_002F2210 = (BeamEffect){
            range_000: 0.1f,
            sprite_rate_004: 0.25f,
            sprite_radius_min_008: 3.0f,
            sprite_radius_max_00C: 10.0f,
            sprite_up_min_010: -1.0f,
            sprite_up_max_014: 1.0f,
            sprite_size_min_018: 2.5f,
            sprite_size_max_01C: 4.0f,
            sprite_life_min_020: 25.0f,
            sprite_life_max_024: 35.0f,
            sprite_speed_min_028: 0.8000001f,
            sprite_speed_max_02C: 1.2f,
            sprite_bright_min_030: 0.8f,
            sprite_bright_max_034: 1.0f,
            sprite_pull_038: 0.011000001f,
            sprite_color_03C: 0xC0AAAAAA,
            sprite_wind_growth_040: 0.5f,
            streak_rate_04C: 0.0001f,
            streak_radius_max_054: 0.05f,
            streak_up_min_058: -0.9f,
            streak_up_max_05C: -0.85f,
            streak_size_min_060: 0.2f,
            streak_size_max_064: 0.3f,
            streak_life_min_068: 5.0f,
            streak_life_max_06C: 6.0f,
            streak_speed_min_070: 0.5f,
            streak_speed_max_074: 0.8000001f,
            streak_bright_min_078: 0.6f,
            streak_bright_max_07C: 0.8f,
            streak_stretch_084: 0.5f,
            streak_color_088: 0xFFFFFFFF,
            streak_wind_growth_08C: 0.5f,
            smoke_rate_098: 0.75f,
            smoke_radius_min_09C: 3.0f,
            smoke_radius_max_0A0: 10.0f,
            smoke_scale_0A4: 1.0f,
            smoke_size_min_0A8: 4.0f,
            smoke_size_max_0AC: 7.0f,
            smoke_life_min_0B0: 20.0f,
            smoke_life_max_0B4: 35.0f,
            smoke_speed_min_0B8: 2.0f,
            smoke_speed_max_0BC: 4.0f,
            smoke_base_0C0: 0.3f,
            smoke_ambient_0C4: 0.5f,
            smoke_shade_0C8: 0.1f,
            smoke_diffuse_0CC: 0.5f,
            smoke_color_0D0: 0x00FFFFFF,
            smoke_axis_0D4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0E0: 0.004444445f,
            smoke_drag_0E4: powf(0.55f, 1.0f),
            smoke_fire_start_0E8: 1.0f,
            smoke_fire_end_0EC: 4.0f,
            smoke_soot_start_0F0: 4.0f,
            smoke_soot_end_0F4: 1.0f,
            smoke_fade_rate_0F8: 1.0f,
            smoke_wind_growth_0FC: 0.5f,
            flash_life_108: 1.0f,
            flash_size_start_10C: 0.001f,
            flash_size_end_110: 0.001f,
            flash_color_start_114: 0xFFFFFFFF,
            flash_color_end_118: 0xFF000000
        };
        D_002F2360 = (BeamEffect){
            range_000: 0.1f,
            sprite_rate_004: 0.1f,
            sprite_radius_max_00C: 0.025f,
            sprite_up_min_010: -0.9f,
            sprite_up_max_014: -0.85f,
            sprite_size_min_018: 0.15f,
            sprite_size_max_01C: 0.25f,
            sprite_life_min_020: 15.0f,
            sprite_life_max_024: 20.0f,
            sprite_speed_min_028: 0.0625f,
            sprite_speed_max_02C: 0.125f,
            sprite_bright_min_030: 0.8f,
            sprite_bright_max_034: 1.0f,
            sprite_pull_038: 0.011111112f,
            sprite_color_03C: 0xC0AAAAAA,
            sprite_wind_growth_040: 1.0f,
            streak_rate_04C: 0.25f,
            streak_radius_max_054: 0.05f,
            streak_up_min_058: -0.9f,
            streak_up_max_05C: -0.85f,
            streak_size_min_060: 0.3f,
            streak_size_max_064: 0.4f,
            streak_life_min_068: 5.0f,
            streak_life_max_06C: 6.0f,
            streak_speed_min_070: 0.25f,
            streak_speed_max_074: 0.40000004f,
            streak_bright_min_078: 0.6f,
            streak_bright_max_07C: 0.8f,
            streak_stretch_084: 1.0f,
            streak_color_088: 0xFF999999,
            streak_wind_growth_08C: 1.5f,
            smoke_rate_098: 0.7f,
            smoke_radius_max_0A0: 0.05f,
            smoke_scale_0A4: 1.0f,
            smoke_size_min_0A8: 0.4f,
            smoke_size_max_0AC: 0.6f,
            smoke_life_min_0B0: 8.0f,
            smoke_life_max_0B4: 13.0f,
            smoke_speed_min_0B8: 0.25f,
            smoke_speed_max_0BC: 0.5f,
            smoke_base_0C0: 0.3f,
            smoke_ambient_0C4: 0.5f,
            smoke_shade_0C8: 0.1f,
            smoke_diffuse_0CC: 0.5f,
            smoke_color_0D0: 0x00FFFFFF,
            smoke_axis_0D4: {0.0f, -1.0f, 0.0f},
            smoke_lift_0E0: 0.004444445f,
            smoke_drag_0E4: powf(0.35f, 1.0f),
            smoke_fire_start_0E8: 4.0f,
            smoke_fire_end_0EC: 2.0f,
            smoke_soot_start_0F0: 1.0f,
            smoke_soot_end_0F4: 3.0f,
            smoke_fade_rate_0F8: 3.0f,
            smoke_wind_growth_0FC: 1.0f
        };
    }
}
