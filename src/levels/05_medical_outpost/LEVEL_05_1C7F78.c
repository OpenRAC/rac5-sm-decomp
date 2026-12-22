/* RAC5 role
 * Symbol: func_1C7F78
 * Name: UpdateFollowChain
 * Kind: descriptive
 * Subsystem: Actors / Segment chain
 * Confidence: high
 * Behavior: Does nothing when the chain has no source object. Otherwise it
 *   takes the axis vector of the source frame and the part of the source
 *   velocity along that axis, then places seven segments one after another.
 *   Each segment aims at a point its own distance D_00216A60 from the previous
 *   one, along the axis or, when a target is given, along the unit sum of the
 *   axis and the direction to the target. func_1C82C0 moves the segment and
 *   func_1C83D0 restores its exact distance, and its position becomes the
 *   start of the next one.
 * Evidence: func_1C83D0 places its first point at the given distance from
 *   the second, func_07DE50 returns the anchor point of the target, and
 *   func_0390A0 returns the frame of the source. Which model uses the chain is
 *   not known from this body.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1C7F78; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1C7F78 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x288];
    Vec3 velocity;
} Source;

typedef struct {
    Source *source;
} Work;

typedef struct {
    char pad00[0x58];
    Work *work;
} Owner;

struct Mover_1D8EC8 {
    float pos[3];
    float vel[3];
};

typedef struct {
    Vec3 position;
    Vec3 velocity;
    char pad18[0xC];
} Segment;

typedef struct {
    Owner *owner;
    char pad04[8];
    Segment segments[7];
} Chain;

typedef struct {
    char pad00[0x20];
    Vec3 axis;
} Frame;

extern Frame *func_0390A0(Source *object);
extern void func_07DE50(void *object, Vec3 *position, int follow, int drift);
extern void func_1C82C0(Segment *segment, Vec3 *target, Vec3 *push);
extern void func_1C83D0(Vec3 *position, Vec3 *origin, float length);
extern float D_00216A60[7];
extern float sqrtf(float x);

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Add(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static inline void Sub(Vec3 *out, const Vec3 *v)
{
    out->x -= v->x;
    out->y -= v->y;
    out->z -= v->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static inline void MulAdd(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Normalize(Vec3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (lengthSquared < 2.384185791015625e-07f)
        return;
    inverse = 1.0f / Sqrt(lengthSquared);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

void func_1C7F78(Chain *chain, const Vec3 *origin, void *target)
{
    Source *source = chain->owner->work->source;
    Vec3 axis;
    Vec3 position;
    Vec3 push;
    Vec3 movement;
    Vec3 direction;
    int i;

    if (source == 0)
        return;
    Copy(&axis, &func_0390A0(source)->axis);
    Copy(&position, origin);
    Copy(&push, &source->velocity);
    Scale(&push, &axis, Dot(&push, &axis));

    for (i = 0; i < 7; i++) {
        if (target != 0) {
            func_07DE50(target, &direction, 0, 0);
            Sub(&direction, &position);
            Normalize(&direction);
            Add(&direction, &axis);
            Normalize(&direction);
            MulAdd(&movement, &position, &direction, D_00216A60[i]);
        } else {
            MulAdd(&movement, &position, &axis, D_00216A60[i]);
        }
        func_1C82C0(&chain->segments[i], &movement, &push);
        func_1C83D0(&chain->segments[i].position, &position, D_00216A60[i]);
        Copy(&position, &chain->segments[i].position);
    }
}
