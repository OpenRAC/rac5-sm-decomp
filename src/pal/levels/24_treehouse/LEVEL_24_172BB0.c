/* RAC5 role
 * Symbol: func_172BB0
 * Name: InitMiniTurretDefaults
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Resets the reference point, clears the 40-byte settings block and copies the
 *   turret template. Sets the first scale to 1.25 and the final parameter to -0.125.
 * Evidence: func_172C90 supplies 1 and 0xFFFF. UpdateMiniTurretGlove uses D_00360C58. The
 *   individual motion parameters are only partly understood.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x173F98
 */
typedef struct {
    float f[2];
    int flag;
} Vec12;

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

typedef struct {
    Vec12 v;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
} Body;

extern Head D_00360C48;
extern Body D_00360C58;
extern float D_001F19A8;
extern Vec12 D_001F1B28;
extern void *memset(void *s, int c, unsigned int n);

void func_172BB0(void *p, int flag)
{
    if (flag == 0xFFFF && p != 0)
    {
        D_00360C48.a = 0;
        D_00360C48.b = 0;
        D_00360C48.c = 0;
        D_00360C48.d = 1.0f;
        memset(&D_00360C58, 0, 40);
        D_00360C58.v = D_001F1B28;
        D_00360C58.f0C = 1.25f;
        D_00360C58.f10 = D_001F19A8;
        D_00360C58.f14 = 0.64f;
        D_00360C58.f18 = 0.7f;
        D_00360C58.f1C = 0.99215674f;
        D_00360C58.f20 = -0.125f;
    }
}
