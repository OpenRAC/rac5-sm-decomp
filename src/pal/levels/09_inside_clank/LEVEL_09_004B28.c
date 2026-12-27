/* RAC5 role
 * Symbol: func_004B28
 * Name: ReadCameraStick
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: medium
 * Behavior: Convert enabled stick axes into horizontal and vertical camera adjustments.
 *   Scale sensitivity by the square of 30/25 and record the last frame with input.
 * Evidence: func_002E28 runs this in the camera update. Option 4 reverses the horizontal
 *   input and flag 11 gates the vertical adjustment.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x004B58
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Player {
    char pad0[0x40];
    unsigned long long flags;
    char pad48[0x10C];
    int f154;
    char pad158[0xD8];
    float f230;
    char pad234[0x40];
    float f274;
    float f278;
    float f27C;
    float f280;
    int f284;
} Player;

typedef struct Input { char pad0[0x38]; float x; float y; } Input;
typedef struct Cfg { char pad0[0x28]; float f28; float f2C; } Cfg;

extern Player *D_001D9054[];
#define BIT(n) ((unsigned char)(D_001D9054[0]->flags >> (n)) & 1)
extern Cfg *D_001DDDAC[];
extern int D_001DDDB8;
extern Input *func_084868(int a);
extern int func_029258(int a);

void func_004B28(void)
{
    Input *in;
    float a;
    float b;

    in = func_084868(0x1802);
    if (BIT(19)) {
        D_001D9054[0]->f154 = 0;
        D_001D9054[0]->f230 = 1.0f;
    }
    if (BIT(10)) a = -in->x;
    else a = 0.0f;
    if (func_029258(4)) a = -a;
    D_001D9054[0]->f27C = __builtin_fabsf(a);
    D_001D9054[0]->f274 = a * D_001DDDAC[0]->f28 * (0.055850543f * STEP * STEP);
    if (BIT(11)) {
        b = BIT(10) ? -in->y : 0.0f;
        D_001D9054[0]->f280 = __builtin_fabsf(b);
        D_001D9054[0]->f278 = b * D_001DDDAC[0]->f2C * (0.0069813179f * STEP * STEP);
    } else {
        D_001D9054[0]->f278 = 0;
    }
    if (in->x != 0.0f || in->y != 0.0f) {
        D_001D9054[0]->f284 = D_001DDDB8;
        D_001D9054[0]->flags |= 0x10;
    }
}
