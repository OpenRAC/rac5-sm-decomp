/* RAC5 role
 * Symbol: func_035208
 * Name: ConfigureObjectRendering
 * Kind: descriptive
 * Subsystem: Rendering
 * Confidence: medium
 * Behavior: Selects a channel count and applies a sequence of rendering
 *   parameters.
 * Evidence: The flag selects zero or three in calls using channel ten. The
 *   final scalar purpose is unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x035310
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Obj {
    char pad_00[0x20];
    float v_20[4];
    float v_30[4];
};

extern void func_040EE0(int a);
extern void func_041208(int a);
extern void func_003400(float a, float b);
extern void func_003748(int a, int b, float f, float g);
extern void func_0038E8(float *p, int a, int b, float f);
extern void func_003868(float f, int a, float g, int b);
extern void func_0038B8(float f, float g, int a, int b);
extern void func_003718(int a, int b, float f, float g);
extern void func_003190(float *p, int a, float f);
extern void func_003418(int a, int b, int c);
extern void func_003B88(float a, float b);
extern void func_003BA0(float a);
extern void func_01AB30(float *p);

void func_035208(struct Obj *o, int flag)
{
    int n;

    func_040EE0(1);
    func_041208(0);
    func_003400(0.0f, 0.0f);
    n = flag ? 3 : 0;
    func_003748(10, n, 2.25f, 1.0f);
    func_0038E8(o->v_20, 10, n, 0.3f);
    func_003868(0.0f, 10, 1.0f, n);
    func_0038B8(0.5f, 1.0f, 10, n);
    func_003718(10, n, 5.0f, 1.0f);
    func_003190(o->v_30, 0, 0.0f);
    func_003418(1, 0, 1);
    func_003B88(0.5f, 0.1f);
    func_003BA0((2.0f * STEP));
    func_01AB30(o->v_30);
}
