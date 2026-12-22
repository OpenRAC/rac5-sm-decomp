/* RAC5 role
 * Symbol: func_147250
 * Name: DetonateBlastObject
 * Kind: descriptive
 * Subsystem: Weapons / Area damage
 * Confidence: medium
 * Behavior: Plays the sound record D_003A8CC8 for the object when it exists,
 *   runs func_0F5AE0 at the object's position, collects up to ten objects
 *   within a radius of 1.0 and calls each one's class hit handler with row
 *   0x17 or 0x18 of the damage table D_0022DCD8, halving the damage for table
 *   kind 2. Each result is recorded through func_016950 and the blast object
 *   is then released through func_082F58.
 * Evidence: func_01CD48 gathers the objects around the position and
 *   func_024EC0(5, -1) selects between the two damage rows. The linked object
 *   at 0xC gets flag 8 set by func_1406A0 during the query only, which
 *   suggests it is excluded from its own blast; its exact role is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x147250; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x147250 */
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

extern Sound *D_003A8CC8;
extern DamageInfo D_0022DCD8[];
extern char *D_002095A4;

extern void func_0872A0(Object *obj, Sound *sound, void **handle, int loop, int c4, int b1, int prio, int b0, float volume, float pitch, float nearRange, float farRange);
extern void func_0F5AE0(unsigned int index, float *pos);
extern void func_1406A0(char *object, int mask, int bits);
extern unsigned int func_01CD48(Object **out, int max, float *pos, int a, int b, int c, int d, float radius);
extern int func_024EC0(unsigned int slot, int step);
extern int func_016950(char *record, int wanted, Object *object, int mode);
extern void func_082F58(Object *obj, int notify);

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
    return func_024EC0(5, -1) ? 0x18 : 0x17;
}

static __inline__ int ApplyHit(Object *o, short row, float *at, float *dir, Object *by)
{
    ClassInfo *cls = o->cls;
    DamageInfo *e;

    if (cls->hit == 0)
        return -1;
    e = &D_0022DCD8[row];
    return cls->hit(o, e->element, e->hitClass, at, dir, by, GetDamage(e));
}

void func_147250(Object *obj, Blast *blast)
{
    Object *items[12];
    unsigned int n;
    unsigned int i;
    float *pos;
    int ret;

    if (D_003A8CC8 != 0) {
        func_0872A0(obj, D_003A8CC8, 0, 0, 0, 0, 0, 1, D_003A8CC8->volume, D_003A8CC8->pitch, D_003A8CC8->nearRange, D_003A8CC8->farRange);
    }
    pos = obj->pos;
    func_0F5AE0(1, pos);
    if (blast->shield != 0) {
        func_1406A0(blast->shield, -1, 8);
    }
    n = func_01CD48(items, 10, pos, 0x169, 0x101, 2, 1, 1.0f);
    if (blast->shield != 0) {
        func_1406A0(blast->shield, ~8, 0);
    }
    for (i = 0; i < n; i++) {
        Object **slot = &items[i];

        if ((*slot)->cls->hit != 0) {
            ret = ApplyHit(*slot, DamageRow(), obj->pos, obj->dir, obj);
            func_016950(D_002095A4, 5, *slot, ret);
        }
    }
    func_082F58(obj, 1);
}
