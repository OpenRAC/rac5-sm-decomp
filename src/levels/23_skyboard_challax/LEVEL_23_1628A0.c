/* RAC5 role
 * Symbol: func_1628A0
 * Name: StartBeamEffect
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: medium
 * Behavior: Allocates a beam effect and fills it from a moving source. The
 *   start point is the offset rotated by the source matrix plus the source
 *   position, and the end point follows the source axis scaled by the negated
 *   speed plus a velocity. It stores the colours, widths, lifetime and length,
 *   and for each of two colours an optional fade step that is the alpha
 *   divided by the fade time. Nothing happens when no effect slot is free.
 * Evidence: func_0895E8 returns a cleared effect record for a texture taken
 *   from D_00269200, func_116DB0 multiplies the matrix by the offset, and
 *   func_1624D0 is stored as the callback of the record. The effect that calls
 *   it was not identified.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1628A0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1628A0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    Vec3 v;
    float w;
} Vec4;

typedef struct Source {
    char pad00[0x10];
    Vec3 dir;
    float pad1C;
    char pad20[0x10];
    Vec3 pos;
    float pad3C;
} Source;

typedef struct Texture {
    unsigned short id;
    unsigned short pad;
} Texture;

typedef struct BeamState {
    Source *source;
    Vec3 offset;
    char pad10[4];
    short active;
    short frames;
    float fade_step0;
    float fade_step1;
    float fade0;
    float fade1;
    float length;
    Vec3 velocity;
    unsigned int colour0;
    unsigned int colour1;
} BeamState;

typedef struct Beam {
    void (*update)(struct Beam *beam);
    int pad04;
    unsigned int colour0;
    Vec3 start;
    float width0;
    unsigned int colour1;
    Vec3 end;
    float width1;
    BeamState state;
} Beam;

extern Texture D_00269200[];
extern void func_1624D0(Beam *beam);
extern Beam *func_0895E8(int a, int b, unsigned int c, int kind, int last);
extern void func_116DB0(void *dst, void *mat, void *vec);
extern float sqrtf(float x);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static inline float Distance(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    float sq = dx * dx + dy * dy + dz * dz;

    return sqrtf(sq);
}

void func_1628A0(unsigned char kind, Source *source, Vec3 *offset, Vec3 *velocity, float speed, float frames, float width,
                 unsigned int colour0, unsigned int colour1, unsigned char fade0, unsigned char fade1, float fade_time,
                 int slot, int texture, float taper)
{
    Beam *beam;
    BeamState *state;
    Vec4 rotated;
    Vec3 move;

    beam = func_0895E8(kind, slot, D_00269200[texture].id, 0, 0);
    if (beam == 0)
        return;
    beam->colour0 = colour0;
    beam->colour1 = colour1;
    beam->update = func_1624D0;
    func_116DB0(&rotated, source, offset);
    state = &beam->state;
    Add(&beam->start, &rotated.v, &source->pos);
    Scale(&move, &source->dir, -speed);
    Add(&move, &move, velocity);
    Add(&beam->end, &beam->start, &move);
    beam->width0 = width;
    beam->width1 = width * taper;
    state->source = source;
    state->frames = (int)frames;
    state->active = 1;
    Copy(&state->offset, offset);
    Copy(&state->velocity, velocity);
    state->length = Distance(&beam->end, &beam->start);
    if (fade0) {
        state->fade0 = (float)(colour0 >> 24);
        state->colour0 = colour0 & 0xFFFFFF;
        state->fade_step0 = state->fade0 / fade_time;
    } else {
        state->fade_step0 = 0.0f;
    }
    if (fade1) {
        state->fade1 = (float)(colour1 >> 24);
        state->colour1 = colour1 & 0xFFFFFF;
        state->fade_step1 = state->fade1 / fade_time;
    } else {
        state->fade_step1 = 0.0f;
    }
}
