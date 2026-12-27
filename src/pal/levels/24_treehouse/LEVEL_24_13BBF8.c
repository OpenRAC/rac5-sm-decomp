/* RAC5 role
 * Symbol: func_13BBF8
 * Name: DetachAndScalePosition
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Unlinks a matching object, scales the source position and releases active slots.
 * Evidence: The class and key tests guard Unlink and the three coordinate products.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x13CE88
 */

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
};

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_001C7018;
extern const unsigned int D_001ED3A4;
extern Rec *func_034508(Key *k);
extern void func_090798(int *address);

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

static __inline__ void CopyVec(Vec3 *dst, Vec3 *src)
{
    dst->x = src->x * (30.0f * (1.0f / 25));
    dst->y = src->y * (30.0f * (1.0f / 25));
    dst->z = src->z * (30.0f * (1.0f / 25));
}

static __inline__ void Release(int **slot)
{
    if (*slot != 0) {
        if (*slot == D_001C7018.record) {
            D_001C7018.record = 0;
        } else {
            func_090798(*slot);
        }
        *slot = 0;
    }
}

int func_13BBF8(Obj *o, int a1, int a2, int a3, int a4, Other *other)
{
    Data *d;
    Rec *r;
    unsigned int i;

    d = o->data_58;
    if (other != 0) {
        if (other->cls_40->tag_24 == 0x9707D8E6u) {
            if (other->data_58->key_00->id_FC == d->key_00->id_FC) {
                if (o->state_45 == 5) {
                    Unlink(&d->link);
                    r = func_034508(other->data_58->key_00);
                    CopyVec(&d->pos, &r->pos);
                    o->state_45 = 1;
                    *(int *)((char *)d + 0x80) = 0;
                    if (*((unsigned char *)d + 0x8D) != 0) {
                        for (i = 0; i < D_001ED3A4; i++) {
                            Release(&d->slots[i]);
                        }
                        d->flag = 0;
                    }
                }
            }
        }
    }
    return 0;
}
