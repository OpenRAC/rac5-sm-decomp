/* RAC5 role
 * Symbol: func_16ADC0
 * Name: CycleIdleAnimations
 * Kind: inferred
 * Subsystem: Animation / Selection
 * Confidence: medium
 * Behavior: Starts animation four when the countdown expires. When it finishes, returns
 *   to animation three for a random 75 to 224 frames.
 * Evidence: The remainder modulo 150 sets the delay. A large timer prevents immediate
 *   retriggering while animation four runs.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x16C120
 */
typedef struct O {
    char pad0[0x70];
    float timer;
} O;
extern int rand(void);
extern int func_083710(O *o);
extern int func_0833A0(O *o, int a);
extern void func_0835F8(O *o, int a, int b, int c, float x, float y);

void func_16ADC0(O *o)
{
    if (func_083710(o) == 4 && func_0833A0(o, 0)) {
        o->timer = (float)(rand() % 150 + 75);
        func_0835F8(o, 3, 0, 1, 0.15f, 0.0f);
        return;
    }
    o->timer -= 1.0f;
    if (o->timer <= 0.0f) {
        func_0835F8(o, 4, 0, 1, 0.15f, 0.0f);
        o->timer = 2147483648.0f;
    }
}
