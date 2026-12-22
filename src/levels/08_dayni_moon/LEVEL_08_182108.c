/* RAC5 role
 * Symbol: func_182108
 * Name: SetGuardedObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Starts a new state of an object. Clears a flag, then state 0 and
 *   4 start animation 0 once after a trigger byte was set, state 1 looks for a
 *   nearby target and gives the object up when there is none, and states 1 and
 *   2 run a common start function. Stores the new state in the object at the
 *   end.
 * Evidence: func_182998 returns the nearest entry of a list, func_0845F8
 *   removes the object, func_084C98 starts an animation effect and func_204C70
 *   updates the two children of the object. The class of the object and the
 *   names of its states are not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x182108; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x182108 */
typedef struct Sub {
    char pad00[0x10C];
    unsigned char f10C;
    char pad10D[0x154 - 0x10D];
    int f154;
    char pad158[0x164 - 0x158];
    unsigned char f164;
} Sub;

typedef struct Obj {
    char pad00[0x46];
    unsigned char f46;
    char pad47[0x58 - 0x47];
    Sub *sub;
} Obj;

extern const float D_00278928;

extern void *func_183058(Obj *o);
extern int func_182998(Obj *o);
extern void func_204C70(Obj *o);
extern void func_0845F8(Obj *o, int a);
extern void func_084C98(Obj *o, int a, int b, int c, float x, float y);

void func_182108(Obj *o, unsigned char mode)
{
    Sub *s;
    int r;

    s = o->sub;
    func_183058(o);
    s->f164 = 0;
    switch (mode) {
    case 0:
    case 4:
        if (s->f10C) {
            s->f10C = 0;
            func_084C98(o, 0, 0, 1, D_00278928, 0.0f);
        }
        break;
    case 1:
        r = func_182998(o);
        s->f154 = r;
        if (r == 0) {
            func_0845F8(o, 1);
            return;
        }
        func_204C70(o);
        break;
    case 2:
        func_204C70(o);
        break;
    case 3:
    default:
        break;
    }
    o->f46 = mode;
}
