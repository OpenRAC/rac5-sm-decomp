/* RAC5 role
 * Symbol: func_186710
 * Name: InitializeGlobalParameters
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Resets a header and copies a parameter record to global storage.
 * Evidence: The selector test guards memset and the write to D_002E5C40.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x187A80
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern void *memset(void *p, int c, unsigned int n);
extern float powf(float x, float y);

typedef struct {
    float f0, f4, f8, fC, f10, f14;
    int i18;
    float f1C, f20, f24;
    int pad[7];
} Params;

typedef struct {
    int a, b, c;
    float d;
} Head;

extern Head D_002E5C30;
extern Params D_002E5C40;

void func_186710(int a0, int a1)
{
    Params p;
    Params *dst;

    if (a1 == 0xFFFF && a0 != 0) {
        D_002E5C30.a = 0;
        D_002E5C30.b = 0;
        D_002E5C30.c = 0;
        D_002E5C30.d = 1.0f;
        dst = &D_002E5C40;
        memset(&p, 0, sizeof(Params));
        p.f0 = 10.0f;
        p.f4 = 0.5f;
        p.f8 = 0.8f;
        p.fC = 0.3f;
        p.f10 = 1.0f;
        p.f14 = 1.4f;
        p.i18 = 0xFF909090;
        p.f1C = (0.02327106f * STEP);
        p.f20 = 0.0418879017f;
        p.f24 = powf(0.9f, 30.0f * (1.0f / 25));
        *dst = p;
    }
}
