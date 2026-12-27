/* RAC5 role
 * Symbol: func_17CCE0
 * Name: DrawRaceStartCountdown
 * Kind: descriptive
 * Subsystem: Skyboard / Race rules
 * Confidence: high
 * Behavior: Counts down the five seconds before the race. Shows the remaining seconds
 *   rounded up when the display is ready and enters the racing state at zero.
 * Evidence: SetMinigameControllerState gives state 3 a timer of 125 frames. The display
 *   divides by 25 and the final tick requests state 4.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x17E0E0
 */
typedef struct Obj { char pad0[0x45]; unsigned char f45; char pad46[0x70 - 0x46]; float f70; } Obj;
extern char D_00365160[];
extern char D_001F4A20[];
extern float ceilf(float x);
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_0B30D0(int a);
extern void func_17CAE0(Obj *o, int a, int b);
extern void func_05ADA8(float f);
extern int func_09CDA8(int a);
extern void func_0AC270(void *arg0, void *arg1, void *arg2, void *arg3);

void func_17CCE0(Obj *o)
{
    float t;

    func_0B30D0(22);
    t = o->f70 - 1.0f;
    o->f70 = t;
    if (t <= 0.0f) {
        func_17CAE0(o, o->f45, 4);
        return;
    }
    sprintf(D_00365160, D_001F4A20, (int)ceilf(t / 25.0f));
    func_05ADA8(0.0f);
    if (func_09CDA8(0))
        func_0AC270(0, D_00365160, 0, 0);
}
