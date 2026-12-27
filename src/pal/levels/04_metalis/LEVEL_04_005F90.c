/* RAC5 role
 * Symbol: func_005F90
 * Name: ClampPitchStep
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Constrains an angular step and adds it to two fields.
 * Evidence: The bounds on the sum determine which sign of f270 to retain. The axis is inferred.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x005FC0
 */

typedef struct Player {
    char pad0[0x40];
    unsigned long long flags;
    char pad48[0x6C];
    float fB4;
    char pad_B8[0xC4 - 0xB8];
    int fC4;
    char pad_C8[0x270 - 0xC8];
    float f270;
    char pad274[4];
    float f278;
    char pad27C[4];
    float f280;
    char pad284[0x358 - 0x284];
    float f358;
} Player;

extern Player *D_002083D4[];
extern float fabsf(float x);
extern int func_007908(void);
extern float func_0021B8(float a, float b, float c, float d, float e);

void func_005F90(void)
{
    float sum;

    if (D_002083D4[0]->fC4 != 2) {
        D_002083D4[0]->f270 = 0.0f;
        return;
    }
    if (((unsigned char)(D_002083D4[0]->flags >> 11) & 1) && 0.0f < D_002083D4[0]->f278
        && (0.0f < D_002083D4[0]->fB4 || func_007908())) {
        D_002083D4[0]->f270 = 0.0f;
        return;
    }
    D_002083D4[0]->f270 = func_0021B8(D_002083D4[0]->f270, D_002083D4[0]->f278,
        0.0134041281f,
        D_002083D4[0]->f280 * -2.356194496154785f * (1.0f / 25),
        D_002083D4[0]->f280 * 2.356194496154785f * (1.0f / 25));
    sum = D_002083D4[0]->fB4 + D_002083D4[0]->f270;
    if (sum < -0.8726646304130554f) {
        D_002083D4[0]->f270 = (D_002083D4[0]->f270 + fabsf(D_002083D4[0]->f270)) * 0.5f;
    } else if (1.3089970350265503f < sum) {
        D_002083D4[0]->f270 = (D_002083D4[0]->f270 - fabsf(D_002083D4[0]->f270)) * 0.5f;
    }
    D_002083D4[0]->fB4 += D_002083D4[0]->f270;
    D_002083D4[0]->f358 += D_002083D4[0]->f270;
}
