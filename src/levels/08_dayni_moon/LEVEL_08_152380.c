/* RAC5 role
 * Symbol: func_152380
 * Name: DetonateBlastObject
 * Kind: descriptive
 * Subsystem: Weapons / Area damage
 * Confidence: medium
 * Behavior: Plays the sound record D_003E0A48 for the object when it exists,
 *   runs func_0FB378 at the object's position, collects up to ten objects
 *   within a radius of 1.0 and calls each one's class hit handler with row
 *   0x17 or 0x18 of the damage table D_002629D8, halving the damage for table
 *   kind 2. Each result is recorded through func_0167E8 and the blast object
 *   is then released through func_0845F8.
 * Evidence: func_01CD60 gathers the objects around the position and
 *   func_024DE0(5, -1) selects between the two damage rows. The linked object
 *   at 0xC gets flag 8 set by func_14B7D0 during the query only, which
 *   suggests it is excluded from its own blast; its exact role is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x152380; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x152380 */
typedef struct Object Object;

typedef struct {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

typedef struct {
    char pad00[0x20];
    int (*hit)(Object *target, int element, int hitClass, float *at, float *dir, Object *by, float damage);
} ClassInfo;

struct Object {
    char pad00[0x20];
    float dir[4];
    float pos[4];
    ClassInfo *cls;
};

typedef struct {
    char pad00[0xC];
    char *shield;
} Blast;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float nearRange;
    float farRange;
} Sound;

extern Sound *D_003E0A48;
extern DamageInfo D_002629D8[];
extern char *D_0023D4A4;

extern void func_088940(Object *obj, Sound *sound, void **handle, int loop, int c4, int b1, int prio, int b0, float volume, float pitch, float nearRange, float farRange);
extern void func_0FB378(unsigned int index, float *pos);
extern void func_14B7D0(char *object, int mask, int bits);
extern unsigned int func_01CD60(Object **out, int max, float *pos, int a, int b, int c, int d, float radius);
extern int func_024DE0(unsigned int slot, int step);
extern int func_0167E8(char *record, int wanted, Object *object, int mode);
extern void func_0845F8(Object *obj, int notify);

static __inline__ float GetDamage(DamageInfo *e)
{
    if (e->kind >= 0) {
        if (e->kind >= 2) {
            if (e->kind == 2)
                return e->damage * 0.5f;
        }
    }
    return e->damage;
}

static __inline__ int DamageRow(void)
{
    return func_024DE0(5, -1) ? 0x18 : 0x17;
}

static __inline__ int ApplyHit(Object *o, short row, float *at, float *dir, Object *by)
{
    ClassInfo *cls = o->cls;
    DamageInfo *e;

    if (cls->hit == 0)
        return -1;
    e = &D_002629D8[row];
    return cls->hit(o, e->element, e->hitClass, at, dir, by, GetDamage(e));
}

void func_152380(Object *obj, Blast *blast)
{
    Object *items[12];
    unsigned int n;
    unsigned int i;
    float *pos;
    int ret;

    if (D_003E0A48 != 0) {
        func_088940(obj, D_003E0A48, 0, 0, 0, 0, 0, 1, D_003E0A48->volume, D_003E0A48->pitch, D_003E0A48->nearRange, D_003E0A48->farRange);
    }
    pos = obj->pos;
    func_0FB378(1, pos);
    if (blast->shield != 0) {
        func_14B7D0(blast->shield, -1, 8);
    }
    n = func_01CD60(items, 10, pos, 0x169, 0x101, 2, 1, 1.0f);
    if (blast->shield != 0) {
        func_14B7D0(blast->shield, ~8, 0);
    }
    for (i = 0; i < n; i++) {
        Object **slot = &items[i];

        if ((*slot)->cls->hit != 0) {
            ret = ApplyHit(*slot, DamageRow(), obj->pos, obj->dir, obj);
            func_0167E8(D_0023D4A4, 5, *slot, ret);
        }
    }
    func_0845F8(obj, 1);
}
