/* RAC5 role
 * Symbol: func_177048
 * Name: StartTimedSequence
 * Kind: descriptive
 * Subsystem: Animation
 * Confidence: medium
 * Behavior: Loads the default parameters, starts sequence three with a blend of 0.15 and
 *   sets a 50 frame timer.
 * Evidence: D_0022A4C8 supplies the parameter block. The timer is set before func_173850
 *   runs.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1783A8
 */
typedef struct Params {
    int w[7];
} Params;

typedef struct Obj {
    char pad0[0x34];
    float timer;
    char pad38[0x6C];
    Params params;
} Obj;

extern Params D_0022A4C8;
extern void func_1730A0(Obj *o, int mode, float a, float b);
extern void func_173850(Obj *o);

void func_177048(int unused, Obj *o)
{
    o->params = D_0022A4C8;
    func_1730A0(o, 3, 0.0f, 0.15f);
    o->timer = 50.0f;
    func_173850(o);
}
