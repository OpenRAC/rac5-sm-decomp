/* RAC5 role
 * Symbol: func_1447D0
 * Name: InitParticleTables
 * Kind: descriptive
 * Subsystem: Effects / Static data
 * Confidence: high
 * Behavior: Load-time initializer of one source file. When the first
 *   argument is not 0 and the second is 0xFFFF it stores the vector (0, 0, 0,
 *   1) at D_002E4A50, the value of powf(5, 1) at D_002E4A60 and three
 *   consecutive particle setting records at D_002E4A68. The records share
 *   their sizes, speeds and times and differ only in their two colors. It
 *   returns nothing.
 * Evidence: LEVEL_16:0x144CE8 calls it with 1 and 0xFFFF, the usual
 *   arguments of a generated file initializer. The names of the record members
 *   are not known; the last four are two colors and two counts.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x145A80
 */

/* LEVEL_16.REL:0x145A80 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Cfg {
    float f00, f04, f08, f0C;
    float f10, f14, f18, f1C;
    float f20, f24, f28, f2C;
    float f30, f34, f38, f3C;
    unsigned int i40, i44;
    int i48, i4C;
} Cfg;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

extern Vec4 D_002E4A50;
extern float D_002E4A60;
extern Cfg D_002E4A68[3];
extern float powf(float x, float y);

/* The cursor steps past every record, as in an array initializer. */
void func_1447D0(int initialize, int priority)
{
    float *pw;
    Cfg *p;

    if (priority != 0xFFFF || initialize == 0)
        return;

    pw = &D_002E4A60;
    D_002E4A50.x = 0;
    D_002E4A50.y = 0;
    D_002E4A50.z = 0;
    D_002E4A50.w = 1.0f;
    *pw = powf(5.0f, STEP);
    p = D_002E4A68;

    *p = (Cfg){ .f04 = powf(1.0f, STEP), .f08 = 0.25f, .f0C = 0.096f, .f10 = 0.192f,
        .f14 = 0.2f, .f18 = 0.3f, .f24 = -(2.0f * STEP), .f28 = (2.0f * STEP), .f34 = 6.25f, .f38 = 8.25f, .f3C = 1.0f,
        .i40 = 0xFF00FFFF, .i44 = 0xFF40C0FF, .i48 = 8, .i4C = 12 };
    p++;

    *p = (Cfg){ .f04 = powf(1.0f, STEP), .f08 = 0.25f, .f0C = 0.096f, .f10 = 0.192f,
        .f14 = 0.2f, .f18 = 0.3f, .f24 = -(2.0f * STEP), .f28 = (2.0f * STEP), .f34 = 6.25f, .f38 = 8.25f, .f3C = 1.0f,
        .i40 = 0xFF606060, .i44 = 0xFFA0A0A0, .i48 = 8, .i4C = 12 };
    p++;

    *p = (Cfg){ .f04 = powf(1.0f, STEP), .f08 = 0.25f, .f0C = 0.096f, .f10 = 0.192f,
        .f14 = 0.2f, .f18 = 0.3f, .f24 = -(2.0f * STEP), .f28 = (2.0f * STEP), .f34 = 6.25f, .f38 = 8.25f, .f3C = 1.0f,
        .i40 = 0xFF00FFFF, .i44 = 0xFF0000FF, .i48 = 8, .i4C = 12 };
    p++;
}
