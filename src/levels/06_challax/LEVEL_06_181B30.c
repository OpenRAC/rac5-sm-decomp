/* RAC5 role
 * Symbol: func_181B30
 * Name: PickNearestTarget
 * Kind: descriptive
 * Subsystem: Challax / Target selection
 * Confidence: high
 * Behavior: Checks the eight candidate objects of an owner and keeps the
 *   nearest usable one. A candidate is skipped when it is missing, when one of
 *   the bits 0x420 of its flags is set, when it is higher than the owner
 *   (lower for a flipped owner), when it is farther than the best one, or when
 *   it lies outside a cone of about 11 degrees around the facing direction.
 *   The remaining ones need a clear result of func_01F4E0 from one unit above
 *   the owner, with the cell flag 8 of the owner raised during the test. The
 *   index of the winner is stored and func_071A28 receives its position raised
 *   by its part height; without a winner the index becomes -1.
 * Evidence: func_01F4E0 is an accepted directed collision query with
 *   distance, origin and direction, and the limit 0.981627 is the cosine of 11
 *   degrees. The cell table D_0021C4DC is indexed by the pool byte and index
 *   of the handle at 0x58. The flag bit is left raised when the query is
 *   blocked, which is what the code does. The owner class is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x181B30; one complete USA placement
 */

/* LEVEL_06.REL:0x181B30 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Segment {
    Vec3 start;
    Vec3 end;
    Vec3 delta;
} Segment;

typedef struct Cell {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
} Cell;

typedef struct Pool {
    Cell *cells;
    char pad04[0x64];
} Pool;

typedef struct Part {
    char pad00[0x28];
    float height;
    char pad2C[8];
} Part;

typedef struct Shape {
    char pad00[4];
    Part *parts;
} Shape;

typedef struct Turret {
    unsigned short index;
    char pad02;
    unsigned char pool;
    char pad04[4];
    char aim[4];
} Turret;

typedef struct Object {
    char pad00[0x10];
    Vec3 extent;
    char pad1C[4];
    Vec3 direction;
    char pad2C[4];
    Vec3 pos;
    char pad3C[4];
    Shape *shape;
    unsigned char part;
    char pad45;
    unsigned char flipped;
    char pad47[0xD];
    struct Targets *targets;
    Turret *turret;
    char pad5C[8];
    unsigned int flags;
} Object;

typedef struct Targets {
    char pad00[0x10];
    Object *candidates[8];
    char pad30[4];
    signed char selected;
} Targets;

typedef struct Contact {
    float normal[4];
    float point[4];
} Contact;

extern Pool D_0021C4DC[];

extern float sqrtf(float x);
extern int func_01F4E0(float distance, float *output, Contact *contact, const float *origin, const float *direction,
                       unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern void func_071A28(void *o, void *pos, int idx, int a3);

static __inline__ void Copy3(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Sub3(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled3(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Scale3(Vec3 *out, float k, const Vec3 *a)
{
    out->x = k * a->x;
    out->y = k * a->y;
    out->z = k * a->z;
}

static __inline__ float DotFlat(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ Cell *TurretCell(const Turret *t)
{
    return &D_0021C4DC[t->pool].cells[t->index];
}

void func_181B30(Object *o)
{
    Targets *targets = o->targets;
    Turret *turret = o->turret;
    Object *best = 0;
    unsigned int bestIndex = 0;
    float bestDistance = 10000.0f;
    Segment seg;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        Object *c = targets->candidates[i];
        Contact contact;
        Vec3 direction;
        float height;
        float hit;
        float distance;
        float along;
        float length;

        if (c == 0 || (c->flags & 0x420))
            continue;
        height = o->pos.y;
        if (o->flipped) {
            if (c->pos.y < height)
                continue;
        } else {
            if (height < c->pos.y)
                continue;
        }
        Copy3(&seg.start, &o->pos);
        Copy3(&seg.end, &c->pos);
        AddScaled3(&seg.end, &seg.end, &c->extent, 0.5f);
        seg.start.y += 1.0f;
        Sub3(&seg.delta, &seg.end, &seg.start);
        distance = DotFlat(&seg.delta, &seg.delta);
        if (distance > bestDistance)
            continue;
        along = DotFlat(&seg.delta, &o->direction);
        length = sqrtf(distance);
        along /= length;
        if (along < 0.981627f)
            continue;
        Scale3(&direction, 1.0f / length, &seg.delta);
        if (turret->index != 0xFFFF)
            TurretCell(turret)->flags |= 8;
        if (func_01F4E0(length, &hit, &contact, &seg.start.x, &direction.x, 0x828, 0, 0))
            continue;
        if (turret->index != 0xFFFF)
            TurretCell(turret)->flags &= ~8;
        bestIndex = i;
        best = c;
        bestDistance = distance;
    }
    if (best) {
        float height = best->shape->parts[best->part].height;

        if (o->flipped)
            height = -height;
        targets->selected = bestIndex;
        Copy3(&seg.start, &best->pos);
        seg.start.y += height;
        func_071A28(turret->aim, &seg.start, 2, 1000);
    } else {
        targets->selected = -1;
    }
}
