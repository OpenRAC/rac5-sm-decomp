/* RAC5 role
 * Symbol: func_12AAE8
 * Name: HandleSharedOwnerHit
 * Kind: inferred
 * Subsystem: Multiplayer / Weapons
 * Confidence: medium
 * Behavior: Damage callback of an object. When it is hit in state 5 by an
 *   object of class 0x9707D8E6 with the same owner, it unlinks its record,
 *   scales a start position from the owner, changes to state 1 and releases
 *   its extra slots; it returns 0. A hit from an object of kind 11 or 13 of
 *   another team shuts its linked object down and returns 3. All other hits
 *   return 0.
 * Evidence: func_0383B8 compares the owner with the hitting object,
 *   func_037450 returns a record of the owner, and func_0883B0 releases one
 *   slot. That func_0383B8 separates the teams is an inference. The weapon is
 *   not identified.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x12BD48
 */

/* LEVEL_16.REL:0x12BD48 */
typedef struct Link {
    struct Link *next;
    char pad_04[0x10];
    struct Link *prev;
} Link;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Rec {
    char pad_00[0x20];
    Vec3 pos;
} Rec;

typedef struct Data {
    struct Key *key_00;
    Link link;
    char pad_1C[0x3C - 0x1C];
    Vec3 pos;
    char pad_48[0x5C - 0x48];
    int *slots[12];
    char pad_8C;
    unsigned char flag;
} Data;

typedef struct Key {
    char pad_00[0xFC];
    int id_FC;
} Key;

typedef struct Cls {
    char pad_00[0x24];
    unsigned int tag_24;
    char pad_28[0x17];
    unsigned char kind_3F;
} Cls;

typedef struct Obj {
    char pad_00[0x40];
    Cls *cls_40;
    char pad_44;
    unsigned char state_45;
    char pad_46[0x12];
    Data *data_58;
} Obj;

typedef struct Other {
    char pad_00[0x40];
    Cls *cls_40;
    char pad_44[0x14];
    struct Other_Data *data_58;
} Other;

struct Other_Data {
    Key *key_00;
    int pad_04[9];
    int *h28;
};

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_001A43C8;
extern const unsigned int D_001D0EA4;
extern Rec *func_037450(Key *k);
extern void func_0883B0(int *address);
extern int func_0383B8(const void *actor, const void *other);
extern void func_06F940(int *h, int a);

static __inline__ void Unlink(Link *l)
{
    if (l->prev != 0) {
        l->prev->next = l->next;
        if (l->next != 0) {
            l->next->prev = l->prev;
        }
        l->prev = 0;
    }
}

static __inline__ void ScaleVec(Vec3 *dst, Vec3 *src)
{
    dst->x = src->x * (30.0f * (1.0f / 25));
    dst->y = src->y * (30.0f * (1.0f / 25));
    dst->z = src->z * (30.0f * (1.0f / 25));
}

static __inline__ void Release(int **slot)
{
    if (*slot != 0) {
        if (*slot == D_001A43C8.record) {
            D_001A43C8.record = 0;
        } else {
            func_0883B0(*slot);
        }
        *slot = 0;
    }
}

int func_12AAE8(Obj *o, int a1, int a2, int a3, int a4, Other *other)
{
    Data *d;
    Rec *r;
    unsigned int i;
    unsigned char kind;

    d = o->data_58;
    if (other != 0) {
        if (other->cls_40->tag_24 == 0x9707D8E6u && other->data_58->key_00->id_FC == d->key_00->id_FC
            && o->state_45 == 5) {
            Unlink(&d->link);
            r = func_037450(other->data_58->key_00);
            ScaleVec(&d->pos, &r->pos);
            o->state_45 = 1;
            *(int *)((char *)d + 0x80) = 0;
            if (*((unsigned char *)d + 0x8D) != 0) {
                for (i = 0; i < D_001D0EA4; i++) {
                    Release(&d->slots[i]);
                }
                d->flag = 0;
            }
        } else if (other != 0) {
            kind = other->cls_40->kind_3F;
            if (kind != 0xD && kind != 0xB)
                return 0;
            if (func_0383B8(d->key_00, other) == 0)
                return 0;
            if (*(int **)((char *)d + 0x28) == 0)
                return 0;
            func_06F940(*(int **)((char *)d + 0x28), 1);
            return 3;
        }
    }
    return 0;
}
