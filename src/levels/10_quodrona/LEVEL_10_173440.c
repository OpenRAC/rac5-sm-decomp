/* RAC5 role
 * Symbol: func_173440
 * Name: StepQueuedAnimation
 * Kind: descriptive
 * Subsystem: Animation / Playback
 * Confidence: medium
 * Behavior: Starts the queued entry of an object once the current one has less
 *   time left than the fade and one more frame of 1/30 second. A queued entry
 *   with a fade time is blended in; without one it is started at once, unless it
 *   is the current entry and func_1732B0 reports that it repeats. Without a
 *   queued entry, the current one is cleared when its end is reached.
 * Evidence: func_1731E8 and func_173168 return the time and the length of the
 *   current entry. The disc leaves the queued index in the second argument
 *   register for func_1730A0, which reads it there and stores it as the current
 *   index. The meaning of the result of func_1732B0 is inferred.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x173440; one complete USA placement
 */

/* LEVEL_10:0x173440 -- chooses a next entry from timing values and applies it. */
typedef struct O { char pad[0xE4]; int e4; int e8; float ec; } O;
extern int func_173020(O *);
extern float func_1731E8(O *);
extern float func_173168(O *, int);
extern void func_1730A0(O *, int, float, float);
extern int func_1732B0(O *o, int index);
extern void func_173028(O *, int, float);
void func_173440(O *o)
{
    int idx = func_173020(o);
    float a, b;
    int cur;
    if (idx == -1) {
        b = 0.0f;
        a = b;
    } else {
        a = func_1731E8(o);
        b = func_173168(o, idx);
    }
    cur = o->e8;
    if (cur != -1) {
        float g = o->ec;
        if (b - g <= a + 0.033333335f) {
            a = 0.0f;
            if (a < g)
                func_1730A0(o, cur, a, g);
            else {
                if (o->e4 == cur && func_1732B0(o, cur))
                    return;
                func_173028(o, o->e8, a);
            }
        }
    } else {
        if (b <= a + 0.033333335f)
            o->e4 = cur;
    }
}
