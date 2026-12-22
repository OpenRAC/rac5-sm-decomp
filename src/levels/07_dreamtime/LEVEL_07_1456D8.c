/* RAC5 role
 * Symbol: func_1456D8
 * Name: ExplodeAtObject
 * Kind: inferred
 * Subsystem: Weapons / Area damage
 * Confidence: high
 * Behavior: Plays the sound record D_003A70C8 and the effect number 1 at the
 *   object's position. When the owner slot holds an object, it hides that
 *   object from the search with flag 8, collects up to ten objects within one
 *   unit, and calls the hit callback of each one with the damage table entry
 *   chosen by the upgrade level of gadget 5; damage kind 2 is halved. Each
 *   result is reported with func_016580, and the object is then taken down
 *   with func_07E7F0.
 * Evidence: D_0022DA58 is the damage table used by the other accepted hit
 *   helpers, func_024BF0 returns a gadget record whose offset 0x3C is the
 *   upgrade level, and func_01CAA8 fills the hit list. The exact weapon is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1456D8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1456D8 */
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
extern DamageInfo D_0022DA58[];
extern int D_00230AE0[];
extern Sound *D_003A70C8;
extern char *D_002088E4;

extern void func_082B38(Object *o, Sound *sound, int a, int b, int c, int d, int e, int f, float f0, float f1, float f2, float f3);
extern void func_0F0730(unsigned int index, float *pos);
extern int func_01CAA8(Object **out, int max, float *pos, int a, int b, int c, int d, float radius);
extern int func_024BF0(int slot, int y);
extern int func_016580(char *record, int wanted, char *object, int mode);
extern void func_07E7F0(Object *o, int notify);

static __inline__ int ApplyHit(Object *o, int index, float *pos, float *dir, Object *source)
{
    ClassInfo *cls = o->cls;
    DamageInfo *info;
    float damage;

    if (cls->hit == 0)
        return -1;
    info = &D_0022DA58[index];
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

void func_1456D8(Object *obj, Object **owner)
{
    Object *hits[10];
    unsigned int count;
    unsigned int i;
    Sound *sound = D_003A70C8;
    Gadget *gadget;
    char *player;
    int result;

    if (sound != 0)
        func_082B38(obj, sound, 0, 0, 0, 0, 0, 1, sound->volume[0], sound->volume[1], sound->volume[2], sound->volume[3]);
    func_0F0730(1, obj->pos);
    count = 0;
    if (*owner != 0) {
        (*owner)->flags |= 8;
        count = func_01CAA8(hits, 10, obj->pos, 0x169, 0x101, 2, 1, 1.0f);
        (*owner)->flags &= ~8;
    }
    for (i = 0; i < count; i++) {
        if (hits[i]->cls->hit != 0) {
            gadget = (Gadget *)func_024BF0(5, -1);
            result = ApplyHit(hits[i], D_00230AE0[gadget->level], obj->pos, obj->dir, obj);
            player = D_002088E4;
            func_016580(player, 5, (char *)hits[i], result);
        }
    }
    func_07E7F0(obj, 1);
}
