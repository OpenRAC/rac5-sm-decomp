/* RAC5 role
 * Symbol: func_140528
 * Name: ExplodeAtObject
 * Kind: inferred
 * Subsystem: Weapons / Area damage
 * Confidence: high
 * Behavior: Plays the sound record D_0039ABC8 and the effect number 1 at the
 *   object's position. When the owner slot holds an object, it hides that
 *   object from the search with flag 8, collects up to ten objects within one
 *   unit, and calls the hit callback of each one with the damage table entry
 *   chosen by the upgrade level of gadget 5; damage kind 2 is halved. Each
 *   result is reported with func_015F60, and the object is then taken down
 *   with func_07CCA0.
 * Evidence: D_00221CE8 is the damage table used by the other accepted hit
 *   helpers, func_023F90 returns a gadget record whose offset 0x3C is the
 *   upgrade level, and func_01BA68 fills the hit list. The exact weapon is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x140528; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x140528 */
typedef struct Object Object;

typedef struct {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

typedef struct {
    char pad00[0x20];
    int (*hit)(Object *self, int element, int hitClass, float *pos, float *dir, Object *source, float damage);
} ClassInfo;

struct Object {
    char pad00[0xC];
    unsigned short flags;
    char pad0E[0x20 - 0xE];
    float dir[4];
    float pos[4];
    ClassInfo *cls;
};

typedef struct {
    char pad00[0x3C];
    int level;
} Gadget;

typedef struct {
    char pad00[0x14];
    float volume[4];
} Sound;

/* The attack damage table: 16 bytes per entry (kind, damage, element, hit class). */
extern DamageInfo D_00221CE8[];
extern int D_00224D40[];
extern Sound *D_0039ABC8;
extern char *D_001FD5E4;

extern void func_081000(Object *o, Sound *sound, int a, int b, int c, int d, int e, int f, float f0, float f1, float f2, float f3);
extern void func_0EF270(unsigned int index, float *pos);
extern int func_01BA68(Object **out, int max, float *pos, int a, int b, int c, int d, float radius);
extern int func_023F90(int slot, int y);
extern int func_015F60(char *record, int wanted, char *object, int mode);
extern void func_07CCA0(Object *o, int notify);

static __inline__ int ApplyHit(Object *o, int index, float *pos, float *dir, Object *source)
{
    ClassInfo *cls = o->cls;
    DamageInfo *info;
    float damage;

    if (cls->hit == 0)
        return -1;
    info = &D_00221CE8[index];
    switch (info->kind) {
    case 2:
        damage = info->damage * 0.5f;
        break;
    case 0:
    case 1:
    default:
        damage = info->damage;
        break;
    }
    return cls->hit(o, info->element, info->hitClass, pos, dir, source, damage);
}

void func_140528(Object *obj, Object **owner)
{
    Object *hits[10];
    unsigned int count;
    unsigned int i;
    Sound *sound = D_0039ABC8;
    Gadget *gadget;
    char *player;
    int result;

    if (sound != 0)
        func_081000(obj, sound, 0, 0, 0, 0, 0, 1, sound->volume[0], sound->volume[1], sound->volume[2], sound->volume[3]);
    func_0EF270(1, obj->pos);
    count = 0;
    if (*owner != 0) {
        (*owner)->flags |= 8;
        count = func_01BA68(hits, 10, obj->pos, 0x169, 0x101, 2, 1, 1.0f);
        (*owner)->flags &= ~8;
    }
    for (i = 0; i < count; i++) {
        if (hits[i]->cls->hit != 0) {
            gadget = (Gadget *)func_023F90(5, -1);
            result = ApplyHit(hits[i], D_00224D40[gadget->level], obj->pos, obj->dir, obj);
            player = D_001FD5E4;
            func_015F60(player, 5, (char *)hits[i], result);
        }
    }
    func_07CCA0(obj, 1);
}
