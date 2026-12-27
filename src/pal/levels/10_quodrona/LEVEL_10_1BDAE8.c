/* RAC5 role
 * Symbol: func_1BDAE8
 * Name: UpdateTimedTrigger
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: high
 * Behavior: Activates the first target on a flag or volume entry and the second when the
 *   countdown ends. While waiting, submits entry 5870 with parameter 75 and the remaining
 *   seconds.
 * Evidence: Each target receives flag 0x200000. The countdown loses one frame per call
 *   and func_0B7928 receives the remainder divided by 25.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1BEFB0
 */
typedef struct {
    char pad00[0x64];
    unsigned int flags;
} Link;

typedef struct {
    char pad00[4];
    Link *w4;
    Link *w8;
    char *wC;
} Parent;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x54 - 0x46];
    Parent *parent;
    char pad58[0x64 - 0x58];
    unsigned int flags;
    char pad68[0x70 - 0x68];
    float timer;
} Obj;

typedef struct {
    char pad00[0x30];
    float pos[3];
} Globals;

extern Globals D_0023E540;

struct TriggerVolume;
extern int func_084D08(const struct TriggerVolume *volume, const float *point);
extern void func_07CCA0(Obj *o, int mode);
extern void func_0B7928(int first, unsigned char second, float f);

void func_1BDAE8(Obj *o)
{
    Parent *p;
    Globals *g;

    p = o->parent;
    if (o->state == 0) {
        if ((o->flags & 0x200000) == 0) {
            if (p->wC != 0) {
                g = &D_0023E540;
                if (func_084D08((const struct TriggerVolume *)p->wC, g->pos) != 0) {
                    o->flags |= 0x200000;
                }
            }
        }
        if ((o->flags & 0x200000) != 0) {
            if (p->w4 != 0) {
                p->w4->flags |= 0x200000;
            }
            o->state = 1;
        }
    }
    if (o->state == 1) {
        o->timer -= 1.0f;
        if (o->timer <= 0.0f) {
            if (p->w8 != 0) {
                p->w8->flags |= 0x200000;
            }
            func_07CCA0(o, 1);
        } else {
            func_0B7928(0x16EE, 0x4B, o->timer * (1.0f / 25.0f));
        }
    }
}
