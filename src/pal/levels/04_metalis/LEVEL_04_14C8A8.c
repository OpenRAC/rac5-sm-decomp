/* RAC5 role
 * Symbol: func_14C8A8
 * Name: InitAgentsGloveThrow
 * Kind: descriptive
 * Subsystem: Weapons / Agents glove
 * Confidence: high
 * Behavior: Resets the shared vector and initializes throw settings for a nonnull
 *   argument and ID 0xFFFF. Sets the drop to 1.25 and launch speed to 0.64.
 * Evidence: func_13FF60 uses D_00391880 to predict the landing point and passes its
 *   speed to func_13E820 when throwing an agent.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x14DB80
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
    char pad24[1];
    unsigned char f25;
} Body;

extern Head D_003AC070;
extern Body D_003AC080;
extern float D_00235260;
extern Vec12 D_00235438;
extern void *memset(void *s, int c, unsigned int n);

void func_14C8A8(void *p, int flag)
{
    if (flag == 0xFFFF && p != 0)
    {
        D_003AC070.a = 0;
        D_003AC070.b = 0;
        D_003AC070.c = 0;
        D_003AC070.d = 1.0f;
        memset(&D_003AC080, 0, 40);
        D_003AC080.v = D_00235438;
        D_003AC080.f0C = 1.25f;
        D_003AC080.f10 = D_00235260;
        D_003AC080.f14 = 0.64f;
        D_003AC080.f18 = 0.7f;
        D_003AC080.f1C = 0.99215674f;
        D_003AC080.f20 = -0.125f;
        D_003AC080.f25 = 1;
    }
}
