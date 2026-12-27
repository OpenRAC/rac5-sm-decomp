/* RAC5 role
 * Symbol: func_1771D0
 * Name: FadeAfterAnimation
 * Kind: descriptive
 * Subsystem: Graphics
 * Confidence: medium
 * Behavior: Requests a black fade with both intervals set to 38 once progress reaches
 *   0.8. Runs the linked action when the fade check succeeds.
 * Evidence: func_0A7150 gates func_04A878 on channel zero. The return code stays -1 even
 *   when the action runs.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x178530
 */
typedef struct {
    void *w0;
    void *w4;
} Obj;

extern float func_07D0C0(void *a0);
extern void func_0A7118(int a, unsigned int color, int w, int h, int mode, int flag);
extern int func_0A7150(int a);
extern void func_04A878(void *p);

int func_1771D0(void *unused, Obj *o)
{
    if (func_07D0C0(o->w0) >= 0.8f) {
        func_0A7118(0, 0xFF000000u, 38, 38, 2, 0);
        if (func_0A7150(0) != 0)
            func_04A878(o->w4);
    }
    return -1;
}
