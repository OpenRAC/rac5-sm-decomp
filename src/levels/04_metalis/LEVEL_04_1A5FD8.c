/* RAC5 role
 * Symbol: func_1A5FD8
 * Name: UpdatePolarizerBeam
 * Kind: descriptive
 * Subsystem: Weapons / Polarizer beam
 * Confidence: medium
 * Behavior: Update callback of the two-ended beam particle. It releases the
 *   particle at once when the owner has one of the flags 2 or 4. Otherwise it
 *   blends the color of both ends and widens and lengthens the beam with a
 *   smooth step of its phase, places the ends on both sides of the point,
 *   moves them by fixed amounts along two other axes, and shifts both along
 *   the main axis by the width, forward or backward by a flag. The phase grows
 *   by its rate and the particle is released when it passes 1.
 * Evidence: LEVEL_01:0x199F58 creates the particle with the same fields and
 *   stores this address as the update callback. func_12CE88 blends two packed
 *   colors, func_09A948 is PAR_UnitDestroy and D_0020F858 the particle that is
 *   being updated. The functions lie among the callbacks of the class
 *   Polarizer; the names of the axes are inferred. The accepted
 *   LEVEL_01:0x1394D0 and LEVEL_01:0x172560 clear the pointer of a particle
 *   right after the same release call.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1A5FD8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1A5FD8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[0x38];
    unsigned int flags;
} Object;

typedef struct {
    float phase;
    float rate;
    Object *owner;
    float reach;
    Vec3 *point;
    Vec3 *axis;
    Vec3 *side;
    Vec3 *up;
    unsigned char back;
} Pulse;

typedef struct {
    void (*update)(void);
    int pad04;
    unsigned int start_color;
    Vec3 start;
    float start_width;
    unsigned int end_color;
    Vec3 end;
    float end_width;
    Pulse pulse;
} Beam;

typedef struct {
    Beam *beam;
} Current;

extern Current D_0020F858;

extern unsigned int func_12CE88(unsigned int a, unsigned int b, float t);
extern void func_09A948(Beam *beam);

static __inline__ float SmoothStep(const float *from, const float *to, float t)
{
    float square;

    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    square = t * t;
    return (square * -2.0f * t + square * 3.0f) * (*to - *from) + *from;
}

#define RELEASE_PARTICLE(p) \
    do { \
        if (p) { \
            if ((p) == D_0020F858.beam) \
                D_0020F858.beam = 0; \
            else \
                func_09A948(p); \
            (p) = 0; \
        } \
    } while (0)

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddNegative(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float x;
    float y;
    float z;

    x = -b->x;
    out->x = a->x + x;
    y = -b->y;
    out->y = a->y + y;
    z = -b->z;
    out->z = a->z + z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void AddTo(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

void func_1A5FD8(Beam *beam)
{
    Pulse *pulse = &beam->pulse;
    Vec3 offset;

    if (pulse->owner != 0 && (pulse->owner->flags & 6)) {
        RELEASE_PARTICLE(beam);
        return;
    }
    beam->start_color = beam->end_color = func_12CE88(0xAAFFC000, 0xAAFF00FF, pulse->phase);
    {
        float from = 0.0f;
        float to = 0.375f;

        beam->start_width = beam->end_width = SmoothStep(&from, &to, pulse->phase);
    }
    {
        float from = 0.25f;
        float to = 0.375f;

        pulse->reach = SmoothStep(&from, &to, pulse->phase);
    }
    Scale(&offset, pulse->axis, pulse->reach);
    Add(&beam->start, pulse->point, &offset);
    AddNegative(&beam->end, pulse->point, &offset);
    AddScaled(&beam->start, pulse->up, 0.3f);
    AddScaled(&beam->end, pulse->up, 0.3f);
    AddScaled(&beam->start, pulse->side, -0.175f);
    AddScaled(&beam->end, pulse->side, -0.175f);
    if (pulse->back)
        Scale(&offset, pulse->axis, beam->start_width);
    else
        Scale(&offset, pulse->axis, -beam->start_width);
    AddTo(&beam->start, &offset);
    AddTo(&beam->end, &offset);
    pulse->phase += pulse->rate;
    if (pulse->phase > 1.0f)
        RELEASE_PARTICLE(beam);
}
