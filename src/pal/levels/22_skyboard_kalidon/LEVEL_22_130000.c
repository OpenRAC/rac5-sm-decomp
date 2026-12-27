/* RAC5 role
 * Symbol: func_130000
 * Name: DrawRaceStartCountdown
 * Kind: descriptive
 * Subsystem: Skyboard / Race rules
 * Confidence: high
 * Behavior: Counts down the five seconds before the race. Shows the remaining seconds
 *   rounded up when the display is ready and enters the racing state at zero.
 * Evidence: SetMinigameControllerState gives state 3 a timer of 125 frames. The display
 *   divides by 25 and the final tick requests state 4.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x131288
 */
typedef struct Obj { char pad0[0x45]; unsigned char f45; char pad46[0x70 - 0x46]; float f70; } Obj;
extern char D_002E8038[];
extern char D_0017B650[];
extern float ceilf(float x);
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_0AA7E0(int a);
extern void func_12FE00(Obj *o, int a, int b);
extern void func_0571F8(float f);
extern int func_094648(int a);
extern void func_0A3A88(void *arg0, void *arg1, void *arg2, void *arg3);

void func_130000(Obj *o)
{
    float t;

    func_0AA7E0(22);
    t = o->f70 - 1.0f;
    o->f70 = t;
    if (t <= 0.0f) {
        func_12FE00(o, o->f45, 4);
        return;
    }
    sprintf(D_002E8038, D_0017B650, (int)ceilf(t / 25.0f));
    func_0571F8(0.0f);
    if (func_094648(0))
        func_0A3A88(0, D_002E8038, 0, 0);
}
