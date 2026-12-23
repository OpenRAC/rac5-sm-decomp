/* RAC5 role
 * Symbol: func_18C0C0
 * Name: EmitShapedParticle
 * Kind: descriptive
 * Subsystem: Effects / Particle emitter
 * Confidence: high
 * Behavior: Creates one particle through func_0A6508 with an effect record
 *   chosen at random from the emitter's list and stores the given life time
 *   and the emitter in it. The horizontal offset is a random value within the
 *   shape's width, or a random lane when the shape has two or more lanes; the
 *   vertical offset is a random value within the height, and eight phase bytes
 *   get random values below 255. Returns 0 when no particle could be created
 *   and 1 otherwise.
 * Evidence: The effect table D_0021CB1C has 0xCC-byte records; func_0A6508
 *   receives the output count, the record and the requested count 1. The use
 *   of the eight random bytes is still unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x18C0C0; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x18C0C0 */
typedef struct {
    void *owner;
    float speed;
    float x;
    float z;
    float life;
    unsigned char phase[8];
} Particle;

typedef struct {
    float speed;
    char pad04[0xA];
    unsigned char lanes;
    char pad0F;
    float width;
    float height;
} Shape;

typedef struct {
    char pad00[8];
    unsigned char effects[0x10];
    int effectCount;
} EffectList;

typedef struct {
    char pad00[0x54];
    Shape *shape;
    EffectList *list;
} Emitter;

typedef struct {
    char bytes[0xCC];
} Effect;

extern Effect *D_0021CB1C;
extern int rand(void);
extern Particle *func_0A6508(int *out, Effect *effect, int count);

static __inline__ int RandomIndex(int count)
{
    return count ? rand() % count : 0;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

int func_18C0C0(Emitter *emitter, float life)
{
    EffectList *list = emitter->list;
    Shape *shape = emitter->shape;
    int out = 1;
    Particle *particle;

    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 5 of 141 words differ */
        float time = life;
        Effect *effect = &D_0021CB1C[list->effects[RandomIndex(list->effectCount)]];

        particle = func_0A6508(&out, effect, 1);
        if (particle != 0) {
            particle->life = time;
            particle->owner = emitter;
        }
    } while (0);
    if (particle == 0)
        return 0;
    if (shape->lanes < 2 || shape->width == 0.0f) {
        particle->x = RandomRange(-shape->width, shape->width);
    } else {
        int lane = RandomIndex(shape->lanes);
        float width = shape->width;
        float step = (width + width) / width;

        particle->x = (float)lane * step - width;
    }
    particle->speed = shape->speed;
    particle->z = RandomRange(-shape->height, shape->height);
    particle->phase[0] = rand() % 0xFF;
    particle->phase[1] = rand() % 0xFF;
    particle->phase[2] = rand() % 0xFF;
    particle->phase[3] = rand() % 0xFF;
    particle->phase[4] = rand() % 0xFF;
    particle->phase[5] = rand() % 0xFF;
    particle->phase[6] = rand() % 0xFF;
    particle->phase[7] = rand() % 0xFF;
    return 1;
}
