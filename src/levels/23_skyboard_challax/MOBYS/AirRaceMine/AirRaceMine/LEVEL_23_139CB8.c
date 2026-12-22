/* RAC5 role
 * Symbol: func_139CB8
 * Name: SetupAirRaceMineEffect
 * Kind: descriptive
 * Subsystem: Level objects / Air race mine
 * Confidence: medium
 * Behavior: Prepares the shared effect data of the mines when the level is
 *   set up. Allocates a vertex buffer and fills it through a mesh helper,
 *   builds packed draw-command words from texture values in D_00269200, writes
 *   sizes, speeds and colors to the block D_00362E90, and creates the draw
 *   programs. It then looks up three sounds by signature and sets their volume
 *   fields when they are found.
 * Evidence: The body is the level_setup slot of the AirRaceMine class.
 *   func_101F18 is the allocator, func_1B31A8 and func_1B7328 store two and
 *   one helper results in the block, and func_11AEE0 finds a sound by
 *   signature. The names of the individual parameters, and the exact shape
 *   built by func_095238, are not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x139CB8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x139CB8 */
typedef struct Ctl {
    char pad00[0x1C];
    float a;
    float b;
} Ctl;

typedef struct H {
    char pad00[0x34];
    int w34;
    char pad38[0x30];
    int w68;
    char pad6C[0x1F0 - 0x6C];
    int w1F0;
    char pad1F4[4];
    int w1F8;
} H;

extern H D_00269200;
typedef struct G {
    char pad000[0x100];
    int w00;
    float f04;
    float f08;
    float f0C;
    int w10;
    float f14;
    float f18;
    float f1C;
    int w20;
    int w24;
    unsigned int w28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    float f40;
    unsigned int w44;
    unsigned int w48;
    void *w4C;
    int w50;
    int w54;
    int w58;
    int w5C;
    int w60;
    unsigned int w64;
    unsigned int w68;
    unsigned int w6C;
    Ctl *p70;
    Ctl *w74;
    Ctl *p78;
} G;

extern G D_00362E90;
extern char D_001EF5F8[];

extern void *func_101F18(int align, int size, int zero, char *file, int line);
extern void func_095238(float a, float b, void *c, int d, int e, int f);
extern int func_067BC8(unsigned int flags);
extern void func_1B31A8(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_1B7328(int *a0, unsigned int a1);
extern Ctl *func_11AEE0(unsigned int signature);

void func_139CB8(void)
{
    void *v;

    D_00362E90.w50 = 0xCE;
    v = func_101F18(0x10, 0x26A0, 0, D_001EF5F8, 0x3D0);
    D_00362E90.w4C = v;
    func_095238(0.0f, 3.1415927f, v, D_00362E90.w50, 10, 10);
    D_00362E90.w44 = D_00269200.w68 << 16 | 0xE000204D;
    D_00362E90.w48 = D_00269200.w34 << 16 | 0xE000204D;
    D_00362E90.w00 = 0xC;
    D_00362E90.f08 = 1.0f;
    D_00362E90.f04 = 0.25f;
    D_00362E90.f0C = 0.25f;
    D_00362E90.w10 = func_067BC8(D_00362E90.w48);
    D_00362E90.f18 = 0.01f;
    D_00362E90.f1C = 0.01f;
    D_00362E90.w20 = 1;
    D_00362E90.f14 = 0.03f;
    D_00362E90.w24 = 1;
    D_00362E90.f2C = 0.3f;
    D_00362E90.w28 = 0xFFFFC8C8;
    D_00362E90.w64 = D_00269200.w1F0 << 16 | 0x580064D9;
    D_00362E90.w68 = D_00269200.w1F8 << 16 | 0x580024D9;
    D_00362E90.f30 = 0.3f;
    D_00362E90.f34 = 0.01f;
    D_00362E90.f38 = 0.02f;
    D_00362E90.f3C = 0.5f;
    D_00362E90.f40 = 0.75f;
    D_00362E90.w6C = D_00269200.w68 << 16 | 0x580020D9;
    D_00362E90.w54 = 0;
    func_1B31A8(&D_00362E90.w58, D_00362E90.w64, &D_00362E90.w5C, D_00362E90.w68, 0);
    func_1B7328(&D_00362E90.w60, D_00362E90.w6C);
    D_00362E90.p70 = func_11AEE0(0x7106D955);
    if (D_00362E90.p70 != 0) {
        D_00362E90.p70->a = 20.0f;
        D_00362E90.p70->b = 0.4f;
    }
    D_00362E90.w74 = func_11AEE0(0xB7721099);
    D_00362E90.p78 = func_11AEE0(0x486517EA);
    if (D_00362E90.p78 != 0)
        D_00362E90.p78->a = 35.0f;
}
