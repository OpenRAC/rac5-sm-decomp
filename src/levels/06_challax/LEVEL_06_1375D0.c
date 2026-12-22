/* RAC5 role
 * Symbol: func_1375D0
 * Name: DetonateBlastObject
 * Kind: descriptive
 * Subsystem: Weapons / Area damage
 * Confidence: medium
 * Behavior: Plays the sound record D_0037E548 for the object when it exists,
 *   runs func_0E89F0 at the object's position, collects up to ten objects
 *   within a radius of 1.0 and calls each one's class hit handler with row
 *   0x17 or 0x18 of the damage table D_00207BD8, halving the damage for table
 *   kind 2. Each result is recorded through func_0153D0 and the blast object
 *   is then released through func_076268.
 * Evidence: func_01ABE8 gathers the objects around the position and
 *   func_022C68(5, -1) selects between the two damage rows. The linked object
 *   at 0xC gets flag 8 set by func_130A20 during the query only, which
 *   suggests it is excluded from its own blast; its exact role is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1375D0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1375D0 */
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

extern Sound *D_0037E548;
extern DamageInfo D_00207BD8[];
extern char *D_001E34E4;

extern void func_07A5B0(Object *obj, Sound *sound, void **handle, int loop, int c4, int b1, int prio, int b0, float volume, float pitch, float nearRange, float farRange);
extern void func_0E89F0(unsigned int index, float *pos);
extern void func_130A20(char *object, int mask, int bits);
extern unsigned int func_01ABE8(Object **out, int max, float *pos, int a, int b, int c, int d, float radius);
extern int func_022C68(unsigned int slot, int step);
extern int func_0153D0(char *record, int wanted, Object *object, int mode);
extern void func_076268(Object *obj, int notify);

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
    return func_022C68(5, -1) ? 0x18 : 0x17;
}

static __inline__ int ApplyHit(Object *o, short row, float *at, float *dir, Object *by)
{
    ClassInfo *cls = o->cls;
    DamageInfo *e;

    if (cls->hit == 0)
        return -1;
    e = &D_00207BD8[row];
    return cls->hit(o, e->element, e->hitClass, at, dir, by, GetDamage(e));
}

void func_1375D0(Object *obj, Blast *blast)
{
    Object *items[12];
    unsigned int n;
    unsigned int i;
    float *pos;
    int ret;

    if (D_0037E548 != 0) {
        func_07A5B0(obj, D_0037E548, 0, 0, 0, 0, 0, 1, D_0037E548->volume, D_0037E548->pitch, D_0037E548->nearRange, D_0037E548->farRange);
    }
    pos = obj->pos;
    func_0E89F0(1, pos);
    if (blast->shield != 0) {
        func_130A20(blast->shield, -1, 8);
    }
    n = func_01ABE8(items, 10, pos, 0x169, 0x101, 2, 1, 1.0f);
    if (blast->shield != 0) {
        func_130A20(blast->shield, ~8, 0);
    }
    for (i = 0; i < n; i++) {
        Object **slot = &items[i];

        if ((*slot)->cls->hit != 0) {
            ret = ApplyHit(*slot, DamageRow(), obj->pos, obj->dir, obj);
            func_0153D0(D_001E34E4, 5, *slot, ret);
        }
    }
    func_076268(obj, 1);
}
