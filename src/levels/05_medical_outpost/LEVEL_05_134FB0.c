/* RAC5 role
 * Symbol: func_134FB0
 * Name: HitObjectsInRadius
 * Kind: descriptive
 * Subsystem: Combat / Splash damage
 * Confidence: medium
 * Behavior: Collects up to ten objects within one unit of the first
 *   argument's position, with flag 8 of the second argument raised during the
 *   query. For each object whose class has a handler at offset 0x20 it picks a
 *   row of D_00207C58 from the upgrade level of gadget record 5, halves the
 *   row's scale in mode 2, and calls that handler with the row values, the
 *   position and the direction. Each handler result is forwarded to
 *   func_0160C8 together with gadget number 5.
 * Evidence: func_0235C0 returns the gadget record whose field 0x3C is the
 *   upgrade level, and D_0020A4B8 maps that level to a row index. The reading
 *   of the handler as a hit handler is inferred; the meaning of the two row
 *   integers is still unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x134FB0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x134FB0 */
typedef struct Object Object;
typedef struct Projectile Projectile;
typedef int (*HitHandler)(float scale, Object *object, int a, int b, float *pos, float *dir, Projectile *source);

typedef struct Class {
    char pad_00[0x20];
    HitHandler hit;
} Class;

struct Object {
    char pad_00[0x40];
    Class *cls;
};

typedef struct Gadget {
    char pad_00[0x3C];
    int level;
} Gadget;

typedef struct DamageRow {
    int mode;
    float scale;
    int a;
    int b;
} DamageRow;

struct Projectile {
    char pad_00[0x20];
    float dir[4];
    float pos[4];
};

typedef struct Shooter {
    char pad_00[0xC];
    unsigned short flags;
} Shooter;

extern DamageRow D_00207C58[];
extern int D_0020A4B8[];
extern char *D_001E3964;

extern int func_01B980(float radius, Object **found, int capacity, float *pos, int a, int b, int c, int d);
extern int func_0235C0(int slot, int y);
extern int func_0160C8(char *record, int wanted, Object *object, int mode);

static __inline__ float Scale(float value, float factor)
{
    return value * factor;
}

static __inline__ int HitObject(Object *object, int index, float *pos, float *dir, Projectile *source)
{
    Class *cls = object->cls;
    DamageRow *row;
    float scale;

    if (cls->hit == 0) {
        return -1;
    }
    row = &D_00207C58[index];
    switch (row->mode) {
    case 0:
    case 1:
        scale = row->scale;
        break;
    case 2:
        scale = Scale(row->scale, 0.5f);
        break;
    default:
        scale = row->scale;
        break;
    }
    return cls->hit(scale, object, row->a, row->b, pos, dir, source);
}

void func_134FB0(Projectile *self, Shooter *shooter)
{
    Object *found[10];
    unsigned int count;
    unsigned int i;
    int result;

    shooter->flags |= 8;
    count = func_01B980(1.0f, found, 10, self->pos, 0x169, 0x101, 2, 1);
    shooter->flags &= ~8;
    for (i = 0; i < count; i++) {
        Object **slot = &found[i];

        if ((*slot)->cls->hit != 0) {
            result = HitObject(*slot, D_0020A4B8[((Gadget *)func_0235C0(5, -1))->level], self->pos, self->dir, self);
            func_0160C8(D_001E3964, 5, *slot, result);
        }
    }
}
