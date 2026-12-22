/* RAC5 role
 * Symbol: func_167BA0
 * Name: ConveyorBeltActivate
 * Kind: descriptive
 * Subsystem: Level 04 / Conveyor belt
 * Confidence: high
 * Behavior: Scales the belt speed by one thirtieth, squares its radius and
 *   turns the path offset in the header into an address. It returns 0 when the
 *   belt has no path or when the path has more than 33 points. For each pair
 *   of consecutive points it stores the unit direction and the length of the
 *   segment, then returns 1.
 * Evidence: The body is the activate callback of the ConveyorBelt class. The
 *   offset is added to the base in D_002201B4 and the point count is a
 *   halfword of the path record. The names speed and radius are readings of
 *   how the two header values are scaled.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x167BA0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x167BA0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos;
    float w;
} Point;

typedef struct {
    char pad_00[4];
    Point *points;
    char pad_08[0xC];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
    float speed;
    float radius;
} Header;

typedef struct {
    Vec3 dir;
    float length;
} Segment;

typedef struct {
    Segment segments[32];
    unsigned int count;
} State;

typedef struct {
    char pad_00[0x54];
    Header *header;
    State *state;
} Obj;

extern char *D_002201B4;
extern float sqrtf(float x);

static __inline__ int Relocate(Path **ref)
{
    if (*ref == 0) {
        return 0;
    }
    *ref = (Path *)(D_002201B4 + (int)*ref);
    return 1;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float Normalize3(Vec3 *v)
{
    float len2;
    float len;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.384185791015625e-07f) {
        return 0.0f;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return len;
}

int func_167BA0(Obj *o)
{
    Header *header;
    State *state;
    Path *path;
    unsigned int i;

    header = o->header;
    header->speed *= 0.03333333507180214f;
    header->radius *= header->radius;
    if (!Relocate(&header->path)) {
        return 0;
    }
    path = header->path;
    state = o->state;
    state->count = path->count - 1;
    if (state->count > 32) {
        return 0;
    }
    for (i = 0; i < state->count; i++) {
        Sub3(&state->segments[i].dir, &path->points[i + 1].pos, &path->points[i].pos);
        state->segments[i].length = Normalize3(&state->segments[i].dir);
    }
    return 1;
}
