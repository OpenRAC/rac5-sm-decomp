/* RAC5 role
 * Symbol: func_168868
 * Name: LinkChainToTarget
 * Kind: descriptive
 * Subsystem: Weapons / Chain beam
 * Confidence: medium
 * Behavior: Tries to add a link from its source, or from an earlier link, to
 *   a target. It refuses targets without a hit method, targets blocked by the
 *   team check or status bits, targets already linked, and chains with all
 *   three links in use. Otherwise it creates the link and deals the damage of
 *   the row for the weapon's level. When started from the source at level 2 or
 *   higher, it searches near the new link's end and passes the chain on to one
 *   more target. It returns whether the damage result was 3.
 * Evidence: The damage row is D_001C10A8 at the level plus 0x55, and rows of
 *   mode 1 or 2 are scaled by D_001D1930. The search radius comes from
 *   D_001C94B8 by level. The weapon's name is still unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x168868; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x168868 */
typedef struct Obj Obj;

typedef int (*HitFn)(Obj *target, int flags, int kind, float *pos, float *dir, Obj *source, float damage);

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
} Def;

typedef struct {
    char pad00[0x10];
    Def *def;
    char pad14[0x20 - 0x14];
    HitFn hit;
    char pad24[0x3F - 0x24];
    unsigned char category;
} Class;

typedef struct {
    char pad00[0x59C];
    Obj *held;
} Owner;

typedef struct {
    Owner *owner;
    int pad04;
    unsigned int links[3];
    char pad14[0x30 - 0x14];
    unsigned short level;
    unsigned short shock;
} Chain;

struct Obj {
    char pad00[0x20];
    float dir[4];
    float pos[4];
    Class *cls;
    char pad44[0x58 - 0x44];
    void *state;
    char pad5C[8];
    unsigned int status;
};

typedef struct {
    int mode;
    float damage;
    int flags;
    int kind;
} Damage;

typedef struct {
    char pad00[0x48];
    float pos[3];
} Link;

extern Damage D_001C10A8[];
extern float D_001D1930;
extern float D_001C94E4;
extern float D_001C94B8[];
extern int func_015060(Obj *t);
extern int func_037C18(void *actor, Obj *source);
extern int func_143830(Obj *t);
extern Link *func_143870(unsigned int handle);
extern unsigned int func_1435C0(float *from, Obj *t);
extern void *func_1431B0(Obj *t, int kind, float angle, float time, float scale, Owner *owner);
extern int func_014F80(Owner *owner, int slot, Obj *t, int result);
extern int func_01A3D8(Obj **out, int max, float *pos, int mask, int filter, int a, int b, float range);

static __inline__ float DamageAmount(const Damage *d)
{
    switch (d->mode) {
    case 0:
        return d->damage;
    case 1:
    case 2:
        return D_001D1930 * d->damage;
    default:
        return d->damage;
    }
}

static __inline__ int Hit(Obj *t, int kind, float *pos, float *dir, Obj *source)
{
    Damage *d;

    if (t->cls->hit == 0)
        return -1;
    d = &D_001C10A8[kind];
    return t->cls->hit(t, d->flags, d->kind, pos, dir, source, DamageAmount(d));
}

int func_168868(Obj *o, Obj *t, signed char from)
{
    Obj *near[2];
    Chain *s;
    float *start;
    int found;
    int result;
    int k;
    unsigned int n;
    unsigned int i;

    if (t != 0 && t->cls->hit != 0
        && (!func_015060(t) || func_037C18(*(void **)t->state, o))
        && ((t->cls->def->flags & 2) != 0 || (t->status & 6) == 0)
        && !func_143830(t)) {
        s = o->state;
        found = -1;
        for (k = 0; k < 3; k++) {
            if (func_143870(s->links[k]) == 0) {
                found = k;
                break;
            }
        }
        if (found < 0)
            return 0;
        start = o->pos;
        if (from >= 0) {
            Link *previous = func_143870(s->links[from]);

            if (previous == 0)
                return 0;
            start = previous->pos;
        }
        s->links[found] = func_1435C0(start, t);
        if (s->shock != 0 && t->cls->category == 1)
            func_1431B0(t, s->level + 0x65, 90.0f, D_001C94E4, 3.0f, s->owner);
        result = Hit(t, s->level + 0x55, o->pos, o->dir, o);
        func_014F80(((Chain *)o->state)->owner, 8, t, result);
        if (from < 0 && s->level >= 2) {
            Link *end = func_143870(s->links[found]);

            if (end != 0) {
                n = func_01A3D8(near, 2, end->pos, 0x169, 0x101, 2, 1, D_001C94B8[s->level]);
                for (i = 0; i < n; i++) {
                    Obj *next = near[i];

                    if (next != t && next != s->owner->held && next->cls->hit != 0) {
                        func_168868(o, next, -1);
                        break;
                    }
                }
            }
        }
        return result == 3;
    }
    return 0;
}
