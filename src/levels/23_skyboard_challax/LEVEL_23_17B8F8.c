/* RAC5 role
 * Symbol: func_17B8F8
 * Name: UpdateLockTarget
 * Kind: descriptive
 * Subsystem: Weapons / Lock-on
 * Confidence: medium
 * Behavior: Searches two groups of candidates for the nearest one that has
 *   the required flags, lies within 20 units horizontally and about 22 degrees
 *   of the viewer's forward direction, and can be reached by a test ray from
 *   the object. It stores the winner in the object's tracker and, unless
 *   D_001C7A30 is 1, passes its aim point to func_06F878. When no candidate
 *   qualifies it clears the stored target and sets the tracker's lost flag.
 * Evidence: The angle test compares a normalized horizontal dot product with
 *   0.92718, and the ray is built by func_10BAF0 and tested by func_1040F0.
 *   The aim point is either the group's local offset transformed by
 *   func_116B28 or the candidate's position raised along its up axis; the
 *   meaning of the flag mask 0x407 is still unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x17B8F8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x17B8F8 */
typedef struct {
    float x, y, z;
} V3;

typedef struct {
    char pad00[0x28];
    float height;
    char pad2C[8];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
} Shape;

typedef struct {
    char pad00[0x10];
    V3 up;
    char pad1C[0x14];
    V3 position;
    char pad3C[4];
    Shape *shape;
    unsigned char part;
    char pad45[0x1F];
    unsigned int flags;
    char pad68[0x18];
} Candidate;

typedef struct {
    char pad00[0xC];
    Candidate *items;
    char pad10[0x20];
    int count;
} List;

typedef struct {
    char pad00[8];
    List *list;
    V3 *offset;
} Group;

typedef struct {
    char pad00[0x20];
    V3 forward;
    char pad2C[4];
    V3 position;
} Viewer;

typedef struct {
    char pad00[0xC];
    Candidate *target;
    char aim[0x13D];
    unsigned char lost;
} Tracker;

typedef struct {
    char pad00[0x30];
    V3 position;
    char pad3C[0x1C];
    Tracker *tracker;
} Object;

typedef struct {
    char data[0x30];
} Ray;

extern unsigned char D_001C7A30;
extern Group D_00365130[2];

extern float sqrtf(float x);
extern void func_116B28(V3 *out, Candidate *matrix, V3 *point);
extern void func_10BAF0(V3 *from, V3 *to, Ray *ray);
extern int func_1040F0(Ray *ray, float *distance);
extern void func_06F878(void *aim, V3 *point, int index, int flags);

static __inline__ void CopyV3(V3 *d, V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Subtract(V3 *out, V3 *a, V3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float SquareXZ(V3 *v)
{
    return v->x * v->x + v->z * v->z;
}

static __inline__ void OffsetPoint(V3 *out, V3 *point, V3 *axis, float distance)
{
    out->x = point->x + axis->x * distance;
    out->y = point->y + axis->y * distance;
    out->z = point->z + axis->z * distance;
}

static __inline__ unsigned char IsAimShown(void)
{
    return D_001C7A30 ^ 1;
}

void func_17B8F8(Object *o, Viewer *viewer)
{
    V3 best_point;
    V3 point;
    V3 delta;
    Ray ray;
    V3 probe;
    Candidate *best = 0;
    Group *best_group = 0;
    float best_distance = 0.0f;
    Tracker *tracker = o->tracker;
    Group *group;
    unsigned int i;

    for (i = 0; i < 2 && (group = &D_00365130[i])->list != 0; i++) {
        Candidate *items = group->list->items;
        Candidate *end = items + group->list->count;
        Candidate *item;

        for (item = items; item != end; item++) {
            float dot;
            float distance;
            float square;
            float cosine;

            if ((item->flags & 0x407) != 1)
                continue;
            if (group->offset != 0)
                func_116B28(&point, item, group->offset);
            else
                CopyV3(&point, &item->position);
            Subtract(&delta, &item->position, &viewer->position);
            dot = viewer->forward.x * delta.x + viewer->forward.z * delta.z;
            if (dot < 0.0f)
                continue;
            distance = SquareXZ(&delta);
            if (distance < 0.0001f)
                continue;
            if (distance > 400.0f)
                continue;
            square = SquareXZ(&viewer->forward);
            if (square < 0.0001f)
                continue;
            cosine = dot / (sqrtf(distance) * sqrtf(square));
            if (cosine < 0.92717999f)
                continue;
            if (best != 0 && !(distance < best_distance))
                continue;
            OffsetPoint(&probe, &point, &item->up, 0.3f);
            func_10BAF0(&o->position, &probe, &ray);
            if (func_1040F0(&ray, 0) < 0) {
                best_distance = distance;
                best = item;
                best_group = group;
                CopyV3(&best_point, &point);
            }
        }
    }
    if (best != 0) {
        if (IsAimShown()) {
            if (best_group->offset != 0) {
                func_06F878(tracker->aim, &best_point, 0, 0x3E800);
            } else {
                OffsetPoint(&point, &best->position, &best->up, best->shape->parts[best->part].height);
                func_06F878(tracker->aim, &point, 0, 0x3E800);
            }
        }
        tracker->target = best;
    } else {
        tracker->target = 0;
        tracker->lost = 1;
    }
}
