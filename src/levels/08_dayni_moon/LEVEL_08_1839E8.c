/* RAC5 role
 * Symbol: func_1839E8
 * Name: CollideMovers
 * Kind: descriptive
 * Subsystem: Physics / Mover collisions
 * Confidence: high
 * Behavior: Checks every pair in an array of moving objects for overlap in
 *   the horizontal plane. Objects with flag 4 are skipped. A pair overlaps
 *   when the squared planar distance is below the square of the summed radii;
 *   the two displacements since the stored last positions are then worked out.
 *   When either object has flag 1 the pair goes to func_183C20 with the planar
 *   offset, otherwise to func_183F28 with both displacements.
 * Evidence: Each 32-byte entry holds the object pointer, the last position
 *   and the radius, and func_183F28 receives the array with both indices. What
 *   flags 1 and 4 mean is inferred only from this selection.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1839E8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1839E8 */
typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Body;

typedef struct {
    Body *body;
    char pad04[0x14];
    unsigned char flags;
} Obj;

typedef struct {
    Obj *obj;
    Vec3 last;
    float w10;
    float radius;
    char pad18[8];
} Entry;

extern void *memset(void *p, int c, unsigned int n);
extern void func_183C20(Obj *a, Obj *b, Vec2 *d, float dist, float reach);
extern void func_183F28(Entry *arr, unsigned int i, unsigned int j, Vec3 *va, Vec3 *vb, float reach);

static __inline__ float LengthSquared(const Vec2 *a)
{
    return a->x * a->x + a->y * a->y;
}

static __inline__ void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Clear(void *p, int size)
{
    memset(p, 0, size);
}

static __inline__ void Diff(Vec2 *r, const Vec3 *a, const Vec3 *b)
{
    Clear(r, sizeof(Vec2));
    r->x = b->x - a->x;
    r->y = b->z - a->z;
}

void func_1839E8(Entry *arr, unsigned int n)
{
    Obj *a;
    Obj *b;
    Body *sa;
    Body *sb;
    float dist;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < n; i++) {
        a = arr[i].obj;
        if (a->flags & 4)
            continue;
        for (j = i + 1; j < n; j++) {
            Vec2 d;
            Vec2 r;
            float reach;

            b = arr[j].obj;
            if (b->flags & 4)
                continue;
            sa = a->body;
            sb = b->body;
            Diff(&r, &sa->pos, &sb->pos);
            d = r;
            reach = arr[i].radius + arr[j].radius;
            dist = LengthSquared(&d);
            if (dist < reach * reach) {
                Vec3 va;
                Vec3 vb;

                Subtract(&va, &sa->pos, &arr[i].last);
                Subtract(&vb, &sb->pos, &arr[j].last);
                if ((arr[i].obj->flags & 1) || (arr[j].obj->flags & 1))
                    func_183C20(a, b, &d, dist, reach);
                else
                    func_183F28(arr, i, j, &va, &vb, reach);
            }
        }
    }
}
