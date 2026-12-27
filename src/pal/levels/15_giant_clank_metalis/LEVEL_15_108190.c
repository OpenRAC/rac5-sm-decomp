/* RAC5 role
 * Symbol: func_108190
 * Name: InitShipSetupTables
 * Kind: descriptive
 * Subsystem: Giant Clank / Ships
 * Confidence: medium
 * Behavior: Start-up initialization of one module. When called with a set
 *   first argument and priority 0xFFFF it stores an identity rotation, two
 *   exponential smoothing factors, the setup record of one ship type and the
 *   shapes of its eight gun mounts, with their bones, angle limits, muzzle
 *   places and spring constants.
 * Evidence: The guard on a set first argument and priority 0xFFFF is the
 *   form of a static initializer, and its only caller passes 1 and 0xFFFF.
 *   Accepted functions of the same module read the fields of the 0xCC-byte
 *   records of D_002ED2E8 and the limits of the setup record D_002ED190. The
 *   names of members that no known function reads keep their offsets.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x1093D0
 */

/* LEVEL_15.REL:0x1093D0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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

typedef struct {
    int kind;
    float health;
    float life;
    float value_0C;
    float value_10;
    float value_14;
    float max_speed;
    float acceleration;
    float value_20;
    float value_24;
    float value_28;
    float value_2C;
    float path_step;
    float value_34;
    float spin_scale;
    float value_3C;
    float value_40;
    int value_44;
    int value_48;
    float value_4C;
    float value_50;
    unsigned char value_54;
    float value_58;
    float value_5C;
    int weapon_0;
    float phase_0;
    float period_0;
    int weapon_1;
    float phase_1;
    float period_1;
    int weapon_2;
    float phase_2;
    float period_2;
    int weapon_3;
    float phase_3;
    float period_3;
    int weapon_4;
    float phase_4;
    float period_4;
    int weapon_5;
    float phase_5;
    float period_5;
    int weapon_6;
    float phase_6;
    float period_6;
    int weapon_7;
    float phase_7;
    float period_7;
    float value_C0;
    float value_C4;
    float value_C8;
    float value_CC;
    float value_D0;
    float value_D4;
    float value_D8;
    float value_DC;
    float value_E0;
    float value_E4;
    float value_E8;
    float value_EC;
    float value_F0;
    float value_F4;
    float value_F8;
    float value_FC;
    float value_100;
    float relax_pull;
    float relax_damping;
    float value_10C;
    float value_110;
    float value_114;
    float value_118;
    float value_11C;
    float value_120;
    float value_124;
    float value_128;
    float value_12C;
    float unused_130[9];
    float time_left;
} Setup;

typedef struct {
    int kind;
    int turn_bone;
    int tilt_bone;
    int bone_0C;
    float turn_x;
    float turn_y;
    float turn_z;
    int turn_flip;
    float tilt_x;
    float tilt_y;
    float tilt_z;
    int tilt_flip;
    Vec3 muzzles[6];
    int muzzle_count;
    float muzzle_delay;
    float aim_limit;
    float turn_bias;
    float turn_pull;
    float turn_damping;
    float tilt_low;
    float tilt_high;
    float tilt_bias;
    float tilt_pull;
    float tilt_damping;
    float delay_low;
    float delay_high;
    float turn_offset_low;
    float turn_offset_high;
    float loose_turn_pull;
    float loose_turn_damping;
    float tilt_offset_low;
    float tilt_offset_high;
    float loose_tilt_pull;
    float loose_tilt_damping;
} Gun;

extern Quat D_002ED178;
extern float D_002ED188;
extern float D_002ED18C;
extern Setup D_002ED190;
extern Gun D_002ED2E8[8];

extern float expf(float x);

/* Writes one gun mount and steps to the next one, also after the last. */
#define ADD_GUN(next, shape...) (*(next) = (Gun)shape, (next)++)

void func_108190(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        float *turn_smoothing = &D_002ED188;
        float *thrust_smoothing = &D_002ED18C;
        Gun *gun;

        D_002ED178.x = 0.0f;
        D_002ED178.y = 0.0f;
        D_002ED178.z = 0.0f;
        D_002ED178.w = 1.0f;
        *turn_smoothing = expf(-(1.0f / 25));
        *thrust_smoothing = expf(-(0.5f * STEP));
        D_002ED190 = (Setup){
            .health = 100.0f,
            .life = -1.0f,
            .value_0C = 30.0f * (1.0f / 25),
            .value_10 = (0.022222225f * STEP * STEP),
            .max_speed = (0.6666667f * STEP),
            .acceleration = (0.04444445f * STEP * STEP),
            .value_24 = 1.5707964f,
            .value_28 = 2.3561945f,
            .value_2C = 150.0f,
            .path_step = (0.5f * STEP),
            .value_34 = 750.0f,
            .value_3C = 25.0f,
            .value_40 = 1.0f,
            .value_44 = 5,
            .value_48 = 20,
            .value_50 = 250.0f,
            .value_54 = 1,
            .value_58 = 25.0f,
            .value_5C = 1.0f,
            .weapon_0 = 11,
            .phase_0 = 2.5f,
            .period_0 = 5.0f,
            .weapon_1 = 11,
            .phase_1 = 2.5f,
            .period_1 = 5.0f,
            .weapon_2 = 10,
            .period_2 = 100.0f,
            .weapon_3 = 10,
            .phase_3 = 50.0f,
            .period_3 = 100.0f,
            .weapon_4 = 9,
            .phase_4 = 25.0f,
            .period_4 = 75.0f,
            .weapon_5 = 9,
            .phase_5 = 25.0f,
            .period_5 = 75.0f,
            .weapon_6 = 8,
            .period_6 = 4.25f,
            .weapon_7 = 8,
            .phase_7 = 2.125f,
            .period_7 = 4.25f,
            .value_C0 = 0.00753982225f,
            .value_C4 = (0.0041887905f * STEP),
            .value_C8 = 0.06f,
            .value_CC = 0.1f,
            .value_D0 = (0.020943953f * STEP),
            .value_D4 = (0.041887905f * STEP),
            .value_D8 = 0.02f,
            .value_DC = 0.04f,
            .value_E0 = (0.010471976f * STEP),
            .value_E4 = (0.020943953f * STEP),
            .value_E8 = 0.4f,
            .value_EC = 0.6f,
            .value_F0 = (0.041887905f * STEP),
            .value_F4 = (0.08377581f * STEP),
            .value_F8 = 0.15f,
            .value_FC = 0.3f,
            .value_100 = (0.06666667f * STEP * STEP),
            .relax_pull = (3.0f * (1.0f / 50.0f)),
            .relax_damping = expf(-(3.0f * (1.0f / 50.0f))),
            .value_10C = 1.0f,
            .value_110 = (0.041887905f * STEP),
            .value_114 = (0.062831864f * STEP),
            .value_118 = 0.015f,
            .value_11C = 0.03f,
            .value_120 = (0.041887905f * STEP),
            .value_124 = (0.062831864f * STEP),
            .value_128 = 0.025f,
            .value_12C = 0.04f
        };
        /* the eight mounts in order; the place moves on after each of them */
        gun = D_002ED2E8;
        ADD_GUN(gun, {
            .kind = 2,
            .turn_bone = 11,
            .tilt_bone = 12,
            .bone_0C = 13,
            .turn_x = 1.5707964f,
            .turn_z = -1.5707964f,
            .turn_flip = -1,
            .tilt_x = 1.5707964f,
            .tilt_y = -1.5707964f,
            .tilt_flip = -1,
            .muzzles = {{0.0f, 0.15f, 0.0f}},
            .muzzle_count = 1,
            .aim_limit = 0.94f,
            .turn_bias = 3.1415927f,
            .turn_pull = (0.6666667f * STEP),
            .turn_damping = expf(-(0.6666667f * STEP)),
            .tilt_low = -1.5707964f,
            .tilt_high = 1.5707964f,
            .tilt_bias = -1.3962635f,
            .tilt_pull = (0.6666667f * STEP),
            .tilt_damping = expf(-(0.6666667f * STEP)),
            .delay_low = 12.5f,
            .delay_high = 20.0f,
            .loose_turn_pull = (0.25f * STEP),
            .loose_turn_damping = expf(-(0.25f * STEP)),
            .loose_tilt_pull = (0.25f * STEP),
            .loose_tilt_damping = expf(-(0.25f * STEP))
        });
        ADD_GUN(gun, {
            .kind = 2,
            .turn_bone = 8,
            .tilt_bone = 9,
            .bone_0C = 10,
            .turn_x = 1.5707964f,
            .turn_z = 1.5707964f,
            .turn_flip = -1,
            .tilt_x = -1.5707964f,
            .tilt_y = -1.5707964f,
            .tilt_flip = -1,
            .muzzles = {{0.0f, 0.15f, 0.0f}},
            .muzzle_count = 1,
            .aim_limit = 0.94f,
            .turn_bias = 3.1415927f,
            .turn_pull = (0.6666667f * STEP),
            .turn_damping = expf(-(0.6666667f * STEP)),
            .tilt_low = -1.5707964f,
            .tilt_high = 1.5707964f,
            .tilt_bias = -1.3962635f,
            .tilt_pull = (0.6666667f * STEP),
            .tilt_damping = expf(-(0.6666667f * STEP)),
            .delay_low = 12.5f,
            .delay_high = 20.0f,
            .loose_turn_pull = (0.25f * STEP),
            .loose_turn_damping = expf(-(0.25f * STEP)),
            .loose_tilt_pull = (0.25f * STEP),
            .loose_tilt_damping = expf(-(0.25f * STEP))
        });
        ADD_GUN(gun, {
            .kind = 2,
            .turn_bone = 4,
            .tilt_bone = 5,
            .bone_0C = -1,
            .turn_z = 1.5707964f,
            .turn_flip = -1,
            .tilt_x = 3.1415927f,
            .tilt_y = -1.5707964f,
            .tilt_flip = -1,
            .muzzles = {
                {0.0f, 0.2f, 0.03f},
                {0.0f, 0.2f, -0.03f}
            },
            .muzzle_count = 2,
            .turn_pull = (0.6666667f * STEP),
            .turn_damping = expf(-(0.6666667f * STEP)),
            .tilt_low = -1.134464f,
            .tilt_high = 1.134464f,
            .tilt_bias = -0.87266463f,
            .tilt_pull = (0.6666667f * STEP),
            .tilt_damping = expf(-(0.6666667f * STEP)),
            .delay_low = 12.5f,
            .delay_high = 20.0f,
            .loose_turn_pull = (0.25f * STEP),
            .loose_turn_damping = expf(-(0.25f * STEP)),
            .loose_tilt_pull = (0.25f * STEP),
            .loose_tilt_damping = expf(-(0.25f * STEP))
        });
        ADD_GUN(gun, {
            .kind = 2,
            .turn_bone = 2,
            .tilt_bone = 3,
            .bone_0C = -1,
            .turn_z = 1.5707964f,
            .turn_flip = -1,
            .tilt_x = 3.1415927f,
            .tilt_y = -1.5707964f,
            .tilt_flip = -1,
            .muzzles = {
                {0.0f, 0.2f, 0.03f},
                {0.0f, 0.2f, -0.03f}
            },
            .muzzle_count = 2,
            .turn_pull = (0.6666667f * STEP),
            .turn_damping = expf(-(0.6666667f * STEP)),
            .tilt_low = -1.134464f,
            .tilt_high = 1.134464f,
            .tilt_bias = 0.87266463f,
            .tilt_pull = (0.6666667f * STEP),
            .tilt_damping = expf(-(0.6666667f * STEP)),
            .delay_low = 12.5f,
            .delay_high = 20.0f,
            .loose_turn_pull = (0.25f * STEP),
            .loose_turn_damping = expf(-(0.25f * STEP)),
            .loose_tilt_pull = (0.25f * STEP),
            .loose_tilt_damping = expf(-(0.25f * STEP))
        });
        ADD_GUN(gun, {
            .turn_bone = -1,
            .bone_0C = -1,
            .turn_flip = -1,
            .tilt_flip = 1,
            .muzzles = {
                {0.045f, 0.225f, 0.15f},
                {0.007f, 0.225f, 0.15f},
                {-0.06f, 0.22f, 0.15f},
                {-0.098f, 0.215f, 0.15f},
                {-0.175f, 0.195f, 0.15f},
                {-0.213f, 0.18f, 0.15f}
            },
            .muzzle_count = 6,
            .muzzle_delay = 5.0f,
            .aim_limit = -0.5f,
            .turn_pull = (0.6666667f * STEP),
            .turn_damping = expf(-(0.6666667f * STEP)),
            .tilt_low = -1.134464f,
            .tilt_high = 1.134464f,
            .tilt_bias = -0.87266463f,
            .tilt_pull = (0.6666667f * STEP),
            .tilt_damping = expf(-(0.6666667f * STEP)),
            .delay_low = 12.5f,
            .delay_high = 20.0f,
            .loose_turn_pull = (0.25f * STEP),
            .loose_turn_damping = expf(-(0.25f * STEP)),
            .loose_tilt_pull = (0.25f * STEP),
            .loose_tilt_damping = expf(-(0.25f * STEP))
        });
        ADD_GUN(gun, {
            .turn_bone = -1,
            .bone_0C = -1,
            .turn_flip = -1,
            .tilt_flip = -1,
            .muzzles = {
                {0.045f, 0.225f, 0.15f},
                {0.007f, 0.225f, 0.15f},
                {-0.06f, 0.22f, 0.15f},
                {-0.098f, 0.215f, 0.15f},
                {-0.175f, 0.195f, 0.15f},
                {-0.213f, 0.18f, 0.15f}
            },
            .muzzle_count = 6,
            .muzzle_delay = 5.0f,
            .aim_limit = -0.5f,
            .turn_pull = (0.6666667f * STEP),
            .turn_damping = expf(-(0.6666667f * STEP)),
            .tilt_low = -1.134464f,
            .tilt_high = 1.134464f,
            .tilt_bias = -0.87266463f,
            .tilt_pull = (0.6666667f * STEP),
            .tilt_damping = expf(-(0.6666667f * STEP)),
            .delay_low = 12.5f,
            .delay_high = 20.0f,
            .loose_turn_pull = (0.25f * STEP),
            .loose_turn_damping = expf(-(0.25f * STEP)),
            .loose_tilt_pull = (0.25f * STEP),
            .loose_tilt_damping = expf(-(0.25f * STEP))
        });
        ADD_GUN(gun, {
            .kind = 1,
            .turn_bone = -1,
            .bone_0C = -1,
            .turn_flip = -1,
            .tilt_z = 1.5707964f,
            .tilt_flip = 1,
            .muzzles = {
                {-0.247f, 0.095f, 0.056f},
                {-0.266f, 0.09f, 0.056f},
                {-0.285f, 0.085f, 0.056f},
                {-0.304f, 0.08f, 0.056f},
                {-0.323f, 0.075f, 0.056f},
                {-0.342f, 0.07f, 0.056f}
            },
            .muzzle_count = 6,
            .muzzle_delay = 0.425000012f,
            .aim_limit = 0.707f,
            .turn_pull = (0.6666667f * STEP),
            .turn_damping = expf(-(0.6666667f * STEP)),
            .tilt_low = 1.308997f,
            .tilt_high = 1.5707964f,
            .tilt_pull = (0.6666667f * STEP),
            .tilt_damping = expf(-(0.6666667f * STEP)),
            .delay_low = 12.5f,
            .delay_high = 20.0f,
            .loose_turn_pull = (0.25f * STEP),
            .loose_turn_damping = expf(-(0.25f * STEP)),
            .loose_tilt_pull = (0.25f * STEP),
            .loose_tilt_damping = expf(-(0.25f * STEP))
        });
        ADD_GUN(gun, {
            .kind = 1,
            .turn_bone = -1,
            .bone_0C = -1,
            .turn_flip = -1,
            .tilt_z = -1.5707964f,
            .tilt_flip = -1,
            .muzzles = {
                {-0.247f, 0.095f, 0.056f},
                {-0.266f, 0.09f, 0.056f},
                {-0.285f, 0.085f, 0.056f},
                {-0.304f, 0.08f, 0.056f},
                {-0.323f, 0.075f, 0.056f},
                {-0.342f, 0.07f, 0.056f}
            },
            .muzzle_count = 6,
            .muzzle_delay = 0.425000012f,
            .aim_limit = 0.707f,
            .turn_pull = (0.6666667f * STEP),
            .turn_damping = expf(-(0.6666667f * STEP)),
            .tilt_low = 1.308997f,
            .tilt_high = 1.5707964f,
            .tilt_pull = (0.6666667f * STEP),
            .tilt_damping = expf(-(0.6666667f * STEP)),
            .delay_low = 12.5f,
            .delay_high = 20.0f,
            .loose_turn_pull = (0.25f * STEP),
            .loose_turn_damping = expf(-(0.25f * STEP)),
            .loose_tilt_pull = (0.25f * STEP),
            .loose_tilt_damping = expf(-(0.25f * STEP))
        });
    }
}
