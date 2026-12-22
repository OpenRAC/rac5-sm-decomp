/* RAC5 role
 * Symbol: func_177AE0
 * Name: PlaceSlotEntity
 * Kind: descriptive
 * Subsystem: World objects / Slot spawn
 * Confidence: medium
 * Behavior: Puts the entity of one slot back in place. When flag 8 of the
 *   owner is set the entity is only torn down with func_07E7F0. Otherwise its
 *   saved state is refreshed, its position and up vector are copied from the
 *   slot, its right and forward axes are rebuilt from D_0022CB88 and the up
 *   vector, and its status flags are updated.
 * Evidence: func_07E9A0 reads a packed 4-bit value and func_0849D0 writes
 *   one back, with index 0x400 as the unset value. The right axis is
 *   normalised only when its squared length is not close to zero.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x177AE0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x177AE0 */
typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

extern float sqrtf(float x);

struct Ctx { char p0[0x40 - 0]; struct Sub *f40; char p1[0x5C - 0x44]; int f5C; };

typedef struct Ent {
    V3 right;
    float w0C;
    V3 fwd;
    float w1C;
    V3 up;
    float pad2C;
    V3 pos;
    char pad3C[0x45 - 0x3C];
    unsigned char state;
    char pad46[0x64 - 0x46];
    unsigned int flags;
} Ent;

/* Index 0x400 means that no entity is found. */
typedef struct Handle {
    int index;
} Handle;

typedef struct Slot {
    Ent *ent;
    int pad04;
    V3 pos;
    V3 pos2;
    unsigned char state;
    char pad21[3];
    int f24;
} Slot;

typedef struct Obj {
    char pad00[0x58];
    Slot *slots;
    char pad5C[8];
    unsigned int flags;
} Obj;

extern V3 D_0022CB88;

extern void func_07E7F0(Ent *e, int a);
extern int func_07E9A0(struct Ctx *a0, int *a1);
extern int func_07EA40(Ent *e);
extern void func_082E40(void);
extern void func_0845F8(Ent *e);
extern void func_0849D0(int a, int b);

static __inline__ unsigned int Clr(unsigned int f, unsigned int m)
{
    return f & ~m;
}

static __inline__ void CopyV3(V3 *d, V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Cross(V3 *d, V3 *a, V3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

void func_177AE0(Obj *self, unsigned int idx)
{
    Slot *s;
    Ent *e;
    Handle h;
    int r;
    float len2;
    float inv;

    s = &self->slots[idx & 0xFF];
    s->f24 = 0;
    if (self->flags & 8) {
        func_07E7F0(s->ent, 1);
    } else {
        h.index = 0x400;
        r = func_07E9A0((struct Ctx *)s->ent, &h.index);
        ((void (*)(int a))func_082E40)(func_07EA40(s->ent));
        func_0845F8(s->ent);
        s->ent->flags = s->ent->flags & 0xFFFDFFFF;
        func_0849D0(h.index, r);
        s->ent->state = s->state;
        CopyV3(&s->ent->pos, &s->pos);
        CopyV3(&s->ent->up, &s->pos2);
        e = s->ent;
        Cross(&e->right, &D_0022CB88, &e->up);
        e->w0C = 0.0f;
        len2 = e->right.x * e->right.x + e->right.y * e->right.y + e->right.z * e->right.z;
        if (!(len2 < 2.3841858e-07f)) {
            inv = 1.0f / sqrtf(len2);
            e->right.x = e->right.x * inv;
            e->right.y = e->right.y * inv;
            e->right.z = e->right.z * inv;
        }
        Cross(&e->fwd, &e->up, &e->right);
        e->w1C = 0.0f;
        s->ent->flags = s->ent->flags | 0x20;
        s->ent->flags = s->ent->flags | 0x10;
        s->ent->flags = Clr(Clr(s->ent->flags, 0x08000000), 0x40);
    }
}
