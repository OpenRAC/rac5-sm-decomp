/* RAC5 role
 * Symbol: func_138D08
 * Name: UpdateVisiblePoolEntries
 * Kind: descriptive
 * Subsystem: Level objects / Effect pools
 * Confidence: medium
 * Behavior: Steps the shared table in D_002E49E8, then walks the active
 *   entries of a pool of 0x80-byte records whose low flag bits equal 1. An
 *   entry whose anchor point lies within the radius D_001D34D8 of either
 *   camera is updated; an entry out of range of both releases its object.
 *   Nothing is done when the first camera is not active.
 * Evidence: func_000BF0 selects camera 0 or 1 and func_000DD0 returns the
 *   selected camera when it is active; its position is read at offset 0x30.
 *   func_138FF0 creates and refreshes the entry's data block, and func_06F9A8
 *   releases an object. What the pool entries represent is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x138D08; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x138D08 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Anchor {
    char pad_00[4];
    Vec3 pos;
} Anchor;

typedef struct Handle {
    char pad_00[0x10];
    void *obj;
} Handle;

typedef struct Ent {
    char pad_00[0x4C];
    Anchor *anchor;
    char pad_50[4];
    Handle *handle;
    char pad_58[0xC];
    unsigned int flags;
    char pad_68[0x18];
} Ent;

typedef struct Camera {
    char pad_00[0x30];
    Vec3 pos;
} Camera;

typedef struct Pool {
    char pad_00[0xC];
    Ent *ents;
    char pad_10[0x20];
    int count;
} Pool;

extern float D_001D34D8;
extern char D_002E49E8[];

extern void func_182880(void *value);
extern void func_000BF0(int index);
extern char *func_000DD0(void);
extern void func_06F9A8(void *o);
extern void func_138FF0(Ent *e);

static __inline__ float DistSq(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ int Within(Vec3 *a, Vec3 *b, float r2)
{
    return DistSq(a, b) < r2;
}

static __inline__ int Near(Ent *e, Vec3 *p, float r2)
{
    Anchor *a = e->anchor;

    if (a == 0) {
        return 0;
    }
    return Within(p, &a->pos, r2);
}

static __inline__ void Drop(Ent *e)
{
    Handle *h = e->handle;

    if (h->obj != 0) {
        ((void (*)(void *, int))func_06F9A8)(h->obj, 0);
        h->obj = 0;
    }
}

void func_138D08(Pool *pool)
{
    Camera *a;
    Camera *b;
    Ent *e;
    Ent *end;
    float r2;
    Vec3 *pa;
    Vec3 *pb;

    func_182880(D_002E49E8);
    func_000BF0(0);
    a = (Camera *)func_000DD0();
    func_000BF0(1);
    b = (Camera *)func_000DD0();
    if (a != 0) {
        pa = &a->pos;
        pb = &b->pos;
        r2 = D_001D34D8 * D_001D34D8;
        e = pool->ents;
        end = e + pool->count;
        for (; e != end; e++) {
            if ((e->flags & 7) == 1) {
                if (!Near(e, pa, r2) && !Near(e, pb, r2)) {
                    Drop(e);
                } else {
                    ((void (*)(Ent *, float))func_138FF0)(e, 0.03333333507180214f);
                }
            }
        }
    }
}
