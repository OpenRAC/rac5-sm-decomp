/* RAC5 role
 * Symbol: func_1808F0
 * Name: Lvl05LightTrail::update
 * Kind: recovered
 * Subsystem: Medical outpost / Light trail
 * Confidence: high
 * Behavior: Per-frame update of a light trail between two objects. While it
 *   is idle it waits until both linked objects are in state 10, then starts
 *   the trail with one step. After that it moves a phase from 0 to 1, raises
 *   the number of steps up to 20, lowers it again after the phase has ended
 *   and starts anew at zero. The trail is queued for drawing in each active
 *   frame.
 * Evidence: The class table of the module names this function as the update
 *   callback of Lvl05LightTrail. func_096B38 appends a callback with its
 *   object to the draw list, and func_1809F0 draws the ghosts of the trail.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1808F0; one complete USA placement
 */

/* LEVEL_05.REL:0x1808F0 */
struct Body {
    char pad0[0x45];
    unsigned char b45;
};

struct Link {
    char pad0[4];
    struct Body *p4;
    struct Body *p8;
};

struct Obj {
    char pad0[0x45];
    unsigned char b45;
    unsigned char b46;
    char pad47[0xD];
    struct Link *f54;
    char pad58[0x18];
    float f70;
};

extern void func_1809F0(void *context, void *object);
extern void func_096B38(void *fn, struct Obj *o, int a2, int a3);

void func_1808F0(struct Obj *o)
{
    struct Link *l = o->f54;

    if (o->b45 == 0) {
        if (l->p4->b45 == 10 && l->p8->b45 == l->p4->b45) {
            o->f70 = 0.0f;
            o->b45 = 1;
            o->b46 = 1;
        }
        return;
    }
    o->f70 = o->f70 + 0.0040000006556510925f;
    if (!(o->f70 < 1.0f)) {
        o->f70 = 1.0f;
        o->b46 = o->b46 - 1;
        if (o->b46 == 0) {
            o->f70 = 0.0f;
            return;
        }
    } else if (o->b46 < 0x14) {
        o->b46 = o->b46 + 1;
    }
    func_096B38(func_1809F0, o, 0, 0);
}
