/* LEVEL_07.REL [0x108310, 0x108498). Pinned link: 404/392 bytes, first differing word +0x34.
 * Revisit the float lifetimes, aggregate copy and signed-remainder lowering together with the rand relocation sites.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float period;
    float scale;
    float minimum;
    float maximum;
    int reserved;
    int range[2];
} EffectSettings;

typedef struct Object Object;

typedef struct {
    int age;
    float rate;
    float scale;
    float size;
    Vec3 position;
    Object *owner;
    Vec3 velocity;
    const EffectSettings *settings;
    int angle[2];
} Effect;

extern int D_0021AD48;
extern void *func_099608(int *count, int handle, int requested);
extern int rand(void);

static inline int sample_angle(int range)
{
    unsigned int low = 0u - (unsigned int)range;
    int span = (int)((unsigned int)range - low);
    int offset = span ? rand() % span : 0;

    return (int)(low + (unsigned int)offset);
}

void func_108310(const Vec3 *position, const Vec3 *velocity,
                 const EffectSettings *settings, Object *owner)
{
    float minimum;
    float span;
    float sample;
    int count;
    Effect *effect = func_099608(&count, D_0021AD48, 1);

    if (count != 0) {
        effect->position.x = position->x;
        effect->position.y = position->y;
        effect->position.z = position->z;
        effect->velocity.x = velocity->x;
        effect->velocity.y = velocity->y;
        effect->velocity.z = velocity->z;
        effect->scale = settings->scale;
        effect->settings = settings;
        effect->age = 0;
        effect->rate = 1.0f / (settings->period * 30.0f);
        minimum = settings->minimum;
        span = settings->maximum - minimum;
        sample = (float)rand() * 0x1p-31f;
        effect->size = minimum + span * sample;
        effect->angle[0] = sample_angle(settings->range[0]);
        effect->angle[1] = sample_angle(settings->range[1]);
        effect->owner = owner;
    }
}
