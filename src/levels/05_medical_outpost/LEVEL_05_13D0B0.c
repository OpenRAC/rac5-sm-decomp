/* RAC5 role
 * Symbol: func_13D0B0
 * Name: ApplyContactDamage
 * Kind: descriptive
 * Subsystem: Gadgets / Projectile contact
 * Confidence: medium
 * Behavior: Masks its own body out of the query, tests for a contact at the
 *   object position within 0.1, and returns 0 when nothing is touched or the
 *   object that was hit has one of two excluded class keys. When a moving
 *   object (hit kind 2) with a hit callback is touched, it calls that callback
 *   with the damage entry chosen by the upgrade level of gadget slot 5,
 *   halving the scale when the entry kind equals the hit kind, and reports the
 *   result to func_0160C8. It returns 1 in every other case.
 * Evidence: func_0235C0 returns the gadget record of slot 5 whose word at
 *   0x3C is the upgrade level, D_0020AA78 maps it to an entry of D_00207C58,
 *   and the callback is the slot at 0x20 of the class. That hit kind 2 means a
 *   moving object is read from its use here only.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x13D0B0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x13D0B0 */
typedef struct Object Object;

typedef struct {
    int kind;
    float scale;
    int a;
    int b;
} DamageEntry;

typedef struct {
    char pad00[0xC];
    unsigned short flags;
} Body;

typedef struct {
    char pad00[0x20];
    int (*hit)(Object *o, int a, int b, float *at, float *dir, Object *by, float scale);
    unsigned int key;
} ClassInfo;

typedef struct {
    char pad00[8];
    Body *body;
} State;

struct Object {
    char pad00[0x20];
    float dir[4];
    float pos[4];
    ClassInfo *cls;
    char pad44[0x14];
    State *state;
};

typedef struct {
    float point[3];
    float pad0C;
} Vec;

typedef struct {
    Vec normal;
    Object *object;
    int kind;
} Hit;

typedef struct {
    char pad00[0x3C];
    int index;
} Slot;

extern int D_0020AA78[];
extern DamageEntry D_00207C58[];
extern char *D_001E3964;

extern float func_01ED08(float *contact, Hit *hit, float *point, int mask, int filter, int mode, float fraction);
extern Slot *func_0235C0(int slot, int y);
extern int func_0160C8(char *record, int wanted, char *object, int mode);

static __inline__ int ApplyHit(Object *o, int k, float *at, float *dir, Object *by, int kind)
{
    ClassInfo *cls = o->cls;
    DamageEntry *e;
    float f;

    if (cls->hit == 0)
        return -1;
    e = &D_00207C58[k];
    if (e->kind < 0)
        f = e->scale;
    else if (e->kind >= 2 && e->kind == kind)
        f = e->scale * 0.5f;
    else
        f = e->scale;
    return cls->hit(o, e->a, e->b, at, dir, by, f);
}

int func_13D0B0(Object *obj)
{
    float contact[4];
    Hit hit;
    State *state;
    Object *o;
    ClassInfo *cls;
    Slot *slot;
    float *at;
    float r;
    int kind;
    int ret;

    state = obj->state;
    at = obj->pos;
    state->body->flags |= 8;
    r = func_01ED08(contact, &hit, at, 0x68, 0, 0, 0.1f);
    state->body->flags &= ~8;
    if (r != 0.1f) {
        kind = hit.kind;
        if (kind == 2) {
            o = hit.object;
            cls = o->cls;
            if (cls->key == 0x462E4E09 || cls->key == 0x36919224)
                return 0;
            if (cls->hit != 0) {
                slot = func_0235C0(5, -1);
                ret = ApplyHit(o, D_0020AA78[slot->index], at, obj->dir, obj, kind);
                func_0160C8(D_001E3964, 5, (char *)o, ret);
            }
        }
        return 1;
    }
    return 0;
}
