/* USA LEVEL_01.REL [0x167A08, 0x16807C), two particle bursts.
 * The divpad route emits 1616 of 1652 bytes, first differing at +0x0.
 * Compare the vector and float lifetimes across the two loops to 0x1BE698.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char reserved_00[0x90];
    Vec4 position;
} Emitter;

typedef struct {
    unsigned char reserved_00[0x54];
    Emitter *emitter;
} Obj;

extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern void func_0DB228(int mode, Vec4 *position, Vec4 *direction,
                        unsigned int color, unsigned int alternate,
                        float a, float b, float c, float d, float e,
                        Obj *transform, int count, int effect);

static inline float random_unit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline void place_particles(Vec4 *position, Vec4 *shifted,
                                   Vec4 *direction, const Vec4 *center)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    position->w = 1.0f;
    position->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-9f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radius = sqrtf(1.0f - position->z * position->z);

    position->x = ((cosine * radius) * 0.08f) + center->x;
    position->y = ((sine * radius) * 0.08f) + center->y;
    position->z = (position->z * 0.08f) + center->z;
    shifted->x = position->x + 7.053999900817871f;
    shifted->y = position->y;
    shifted->z = position->z;
    shifted->w = position->w;

    direction->x = 0.0f;
    direction->y = 0.0f;
    direction->z = -1.0f;
    direction->w = 0.0f;
}

void func_167A08(Obj *object)
{
    Emitter *emitter = object->emitter;
    Vec4 position;
    Vec4 shifted;
    Vec4 direction;
    unsigned int i;
    const float duration = 0.0690000057220459f;
    const float variation = 0.0020000040531158447f;

    for (i = 0; i < 3; ++i) {
        float a, b, d, e;

        place_particles(&position, &shifted, &direction, &emitter->position);
        a = random_unit() * 0.0f + 0.20000001788139343f;
        b = random_unit() * 0.059999942779541016f + 0.67f;
        d = random_unit() * variation + duration;
        e = random_unit() * 0.20000001788139343f + 0.0f;

        func_0DB228(3, &position, &direction, 0xFF204080u, 0x00204080u,
                     a, b, 0.25f, d, e, object, 1, 5);
        func_0DB228(2, &position, &direction, 0xFFFFFFFFu, 0xFFFFFFFFu,
                     a, b * 0.5f, 0.25f, d, e, object, 1, 5);
    }

    for (i = 0; i < 3; ++i) {
        float a, b, d, e;

        place_particles(&position, &shifted, &direction, &emitter->position);
        a = random_unit() * 0.0f + 0.20000001788139343f;
        b = random_unit() * 0.059999942779541016f + 0.67f;
        d = random_unit() * duration + variation;
        e = random_unit() * 0.20000001788139343f + 0.0f;

        func_0DB228(3, &shifted, &direction, 0xFF204080u, 0x00204080u,
                     a, b, 0.25f, d, e, object, 1, 5);
        func_0DB228(2, &shifted, &direction, 0xFFFFFFFFu, 0xFFFFFFFFu,
                     a, b * 0.5f, 0.25f, d, e, object, 1, 5);
    }
}
