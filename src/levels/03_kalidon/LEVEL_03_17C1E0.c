/* RAC5 role
 * Symbol: func_17C1E0
 * Name: HookshotUpdate
 * Kind: inferred
 * Subsystem: Gadgets / Hookshot
 * Confidence: high
 * Behavior: Per-frame update of a hookshot target: runs a one-second
 *   triangle pulse, blends the object's tint towards green, or towards yellow
 *   while it is targeted, and submits a 2 by 2 glow at its position. When it
 *   has a path it starts at the current point, aims one unit along the segment
 *   to the next point and then steps along the path with its own speed.
 * Evidence: The body is the update callback of the class registered as
 *   Hookshot. The colors 0x6600FF00 and 0x6600FFFF are selected by the byte at
 *   offset 0x1D of the state, and 0x15A20 is the shared step that moves a
 *   position towards a path target; that the byte means targeted is inferred
 *   from the highlight color.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x17C1E0; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x17C1E0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos_00;
    float pad_0C;
} Point;

typedef struct {
    char pad_00[4];
    Point *points_04;
    char pad_08[0xC];
    unsigned short count_14;
} Path;

typedef struct {
    Path *path_00;
    Vec3 target_04;
    float speed_10;
    char pad_14[9];
    unsigned char targeted_1D;
    unsigned char index_1E;
} State;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[0xA];
    unsigned char started_46;
    char pad_47[0xD];
    State *state_54;
    char pad_58[0x14];
    unsigned int tint_6C;
    float pulse_70;
} Hookshot;

extern unsigned int D_0022036C;
extern unsigned int D_0020EAF4;

extern float sqrtf(float x);
extern void func_09B0D8(Vec3 *pos, unsigned int flags, float width, float height, int color, int b);
extern int func_014D58(Vec3 *pos, Vec3 *target, Path *path, unsigned char *index, int a, int b, float speed, float scale);

static __inline__ float Triangle(float t)
{
    if (t < 0.5f) {
        t = t * 2.0f;
    } else {
        t = 1.0f - (t - 0.5f) * 2.0f;
    }
    return t;
}

static __inline__ unsigned int MakeColor(int r, int g, int b, int a)
{
    return (a << 24) | (b << 16) | (g << 8) | r;
}

static __inline__ unsigned int LerpColor(unsigned int a, unsigned int b, float t)
{
    float keep = 1.0f - t;
    int red = (int)((a & 0xFF) * keep + t * (b & 0xFF));
    int green = (int)(((a >> 8) & 0xFF) * keep + t * ((b >> 8) & 0xFF));
    int blue = (int)(((a >> 16) & 0xFF) * keep + t * ((b >> 16) & 0xFF));
    int alpha = (int)(((a >> 24) & 0xFF) * keep + t * ((b >> 24) & 0xFF));

    return MakeColor(red, green, blue, alpha);
}

static __inline__ Point *NextPoint(Path *path, int index)
{
    Point *next = path->points_04;
    int n = index + 1;

    if (n < path->count_14) {
        next += n;
    }
    return next;
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *d, Vec3 *a)
{
    d->x += a->x;
    d->y += a->y;
    d->z += a->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float s = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(s < 2.3841858e-07f)) {
        float length = sqrtf(s);
        float k = 1.0f / length;

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

void func_17C1E0(Hookshot *o)
{
    State *state = o->state_54;
    unsigned int color;
    float t;
    Path *path;
    Point *point;
    Point *next;

    o->pulse_70 += 0.01f;
    if (o->pulse_70 > 1.0f) {
        o->pulse_70 = 0.0f;
    }
    t = Triangle(o->pulse_70);
    if (state->targeted_1D) {
        color = LerpColor(o->tint_6C, 0x6600FFFF, t);
    } else {
        color = LerpColor(o->tint_6C, 0x6600FF00, t);
    }
    D_0020EAF4 = 0xFFFFFFFF;
    func_09B0D8(&o->pos_30, D_0022036C, 2.0f, 2.0f, color, 0);
    path = state->path_00;
    if (path != 0) {
        if (!o->started_46) {
            point = &path->points_04[state->index_1E];
            next = NextPoint(path, state->index_1E);
            Copy(&o->pos_30, &point->pos_00);
            Sub(&state->target_04, &next->pos_00, &point->pos_00);
            Normalize(&state->target_04);
            Add(&state->target_04, &point->pos_00);
            o->started_46 = 1;
        }
        func_014D58(&o->pos_30, &state->target_04, path, &state->index_1E, 1, 0, state->speed_10, 1.2f);
    }
}
