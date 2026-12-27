/* RAC5 role
 * Symbol: func_1C5420
 * Name: EmitRibbonSparks
 * Kind: descriptive
 * Subsystem: Particles / Ribbons
 * Confidence: high
 * Behavior: Group callback of a ribbon effect. Walks the sample blocks of
 *   the group from the newest to the oldest and looks at every sample whose
 *   elapsed life is below 0.8. With a chance of two in fifteen a sample throws
 *   one spark: its velocity is at a right angle to the tangent and the
 *   direction of the sample, or up when those are parallel, with a random
 *   length, and its position is moved at random within the current width of
 *   the ribbon. The color is one of two, chosen by a byte of the ribbon part.
 * Evidence: LEVEL_01:0x1DD2D0 passes this address to LEVEL_01:0x1DFE40 as a
 *   callback for the group. func_0E1630 creates one particle from position,
 *   velocity, size, growth, lifetime and color, and D_00201A88 is the up
 *   vector used as fallback for normalizing elsewhere. The meaning of the byte
 *   at 4 of the ribbon part is not known.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x1C68E8
 */

/* LEVEL_09.REL:0x1C68E8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float start;
    unsigned char kind;
    char pad05[3];
    float width;
    char pad0C[4];
    float growth;
    char pad14[0x10];
} RibbonPart;

typedef struct {
    char pad00[0x10];
    RibbonPart *parts;
} RibbonStyle;

typedef struct {
    float remaining;
    float step;
    RibbonStyle *style;
    int part;
    Vec3 position;
    Vec3 direction;
    Vec3 tangent;
    float turn;
} RibbonSample;

typedef struct RibbonBlock {
    struct RibbonBlock *next;
    struct RibbonBlock *previous;
    RibbonSample *samples;
    unsigned short first;
    unsigned short count;
} RibbonBlock;

extern const Vec3 D_00201A88;
extern unsigned int D_00212818[];

extern int rand(void);
extern float sqrtf(float x);
extern void func_0E1630(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade, float turn, float spin, unsigned int color, float alpha, int layer, int texture, float drag, int a, int b, int c, unsigned int tint);

static __inline__ float Random(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static __inline__ int Chance(int limit, int total)
{
    return rand() % total <= limit;
}

static __inline__ void Set(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float RandomOffset(float width)
{
    return width * Random() - width * 0.5f;
}

static __inline__ void Cross(Vec4 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetLength(Vec4 *v, float length, const Vec3 *fallback)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (squared < 2.384185791015625e-07f) {
        Set(v, fallback->x, fallback->y, fallback->z);
    } else {
        float scale = length / sqrtf(squared);

        Set(v, scale * v->x, scale * v->y, scale * v->z);
    }
}

static __inline__ void AddSpark(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade, float turn, float spin, unsigned int color, float alpha, int layer, int texture, float drag, unsigned int tint)
{
    func_0E1630(blend, position, velocity, size, growth, life, fade, turn, spin, color, alpha, layer, texture, drag, 1, 0, 0, tint);
}

void func_1C5420(RibbonBlock *group)
{
    RibbonBlock *block;

    for (block = group->previous; block != group; block = block->previous) {
        RibbonSample *sample = &block->samples[block->first];
        RibbonSample *end = sample + block->count;

        do {
            float age = 1.0f - sample->remaining;

            if (age < 0.8f && Chance(1, 15)) {
                RibbonPart *part = &sample->style->parts[sample->part];
                float width = part->width + part->growth * (age - part->start);
                float speed = RandomRange(0.006f, 0.048f);
                Vec4 velocity;
                Vec4 position;
                int color;

                Cross(&velocity, &sample->tangent, &sample->direction);
                velocity.w = 0.0f;
                SetLength(&velocity, speed, &D_00201A88);
                color = part->kind != 128;
                position.x = sample->position.x + RandomOffset(width);
                position.y = sample->position.y;
                position.z = sample->position.z + RandomOffset(width);
                AddSpark(1, &position, &velocity, width * 0.7f, -(0.0015f * STEP * STEP), RandomRange(6.6667995f, 20.833748f), 6.2501245f, 0.02f, 0.0f, D_00212818[color], 1.0f, 3, 11, 0.0f, 0xFFFFFFFF);
            }
            sample++;
        } while (sample != end);
    }
}
