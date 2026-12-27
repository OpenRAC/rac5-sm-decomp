/* RAC5 role
 * Symbol: func_1524C8
 * Name: UpdateBeamEffect
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: high
 * Behavior: Per-frame update of a beam that trails behind an object. It
 *   scrolls the texture offset, places the start point at the rotated offset
 *   of the source object and computes the wanted end point from the axis and
 *   speed of the source plus a velocity. On the first call the end is placed
 *   there; later the end moves a fifth or, when far away, half of the way
 *   toward it, is set back to the same length and takes the wanted height. It
 *   then lowers the alpha of both ends by their fade steps and frees the beam
 *   when the first alpha drops below zero.
 * Evidence: The accepted function at LEVEL_01:0x174FA8 creates the beam,
 *   fills the same fields and installs this function as its callback.
 *   func_103040 rotates a vector by a matrix, func_1981B8 converts a float to
 *   an unsigned integer and func_087CF8 is the particle destroy function.
 *   D_001A5848 holds the record that is being updated. The accepted
 *   LEVEL_01:0x1394D0 and LEVEL_01:0x172560 clear the pointer of a particle
 *   right after the same release call.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x1537C8
 */

/* LEVEL_18.REL:0x1537C8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Object;

typedef struct {
    Object *source;
    Vec3 offset;
    char pad_10[4];
    short first;
    short scroll;
    float start_fade;
    float end_fade;
    float start_alpha;
    float end_alpha;
    float speed;
    Vec3 velocity;
    unsigned int start_color;
    unsigned int end_color;
} BeamState;

typedef struct {
    char pad_00[6];
    unsigned char texture_offset;
    char pad_07;
    unsigned int start_color;
    Vec3 start;
    float start_width;
    unsigned int end_color;
    Vec3 end;
    float end_width;
    BeamState state;
} Beam;

extern struct {
    Beam *record;
} D_001A5848;

extern float sqrtf(float x);
extern void func_087CF8(Beam *record);
extern void func_103040(Vec3 *out, const Object *matrix, const Vec3 *vector);
extern unsigned int func_1981B8(float value);

/* Frees a particle record, or marks it when it is the one being updated, and clears the pointer. */
#define RELEASE(particle)                     \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 4 bytes shorter */ \
        if (particle != 0) {                  \
            if (particle == D_001A5848.record) \
                D_001A5848.record = 0;        \
            else                              \
                func_087CF8(particle);        \
        }                                     \
        particle = 0;                         \
    } while (0)

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddTo(Vec3 *out, const Vec3 *b)
{
    out->x += b->x;
    out->y += b->y;
    out->z += b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *a, float scale)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ void Lerp(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void SetLength(Vec3 *v, float wanted)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length = sqrtf(square);

    Scale(v, v, wanted / length);
}

void func_1524C8(Beam *beam)
{
    BeamState *state = &beam->state;
    Vec3 rotated;
    Vec3 move;
    float length;

    beam->texture_offset = (beam->texture_offset - state->scroll) % 255;
    func_103040(&rotated, state->source, &state->offset);
    Add(&beam->start, &rotated, (Vec3 *)&state->source->position);
    Scale(&move, (Vec3 *)&state->source->up, -state->speed);
    AddTo(&move, &state->velocity);
    length = Length(&move);
    if (state->first) {
        state->first = 0;
        Add(&beam->end, &beam->start, &move);
    } else {
        Vec3 target;
        Vec3 old;
        Vec3 next;
        float follow;

        Add(&target, &beam->start, &move);
        Copy(&old, &beam->end);
        follow = (0.20000001788139343f * STEP);
        if (DistanceSquared(&target, &old) > (state->speed - 1.0f) * (state->speed - 1.0f))
            follow = (0.5f * STEP);
        Lerp(&next, &old, &target, follow);
        Subtract(&move, &next, &beam->start);
        SetLength(&move, length);
        Add(&beam->end, &beam->start, &move);
        beam->end.y = target.y;
    }

    if (state->start_fade != 0.0f) {
        state->start_alpha -= state->start_fade;
        if (state->start_alpha < 0.0f) {
            RELEASE(beam);
            return;
        }
        beam->start_color = (func_1981B8(state->start_alpha) << 24) | state->start_color;
    }
    if (state->end_fade != 0.0f) {
        state->end_alpha -= state->end_fade;
        if (state->end_alpha < 0.0f)
            state->end_alpha = 0.0f;
        beam->end_color = (func_1981B8(state->end_alpha) << 24) | state->end_color;
    }
}
