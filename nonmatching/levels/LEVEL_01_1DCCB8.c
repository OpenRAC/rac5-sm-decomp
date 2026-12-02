/* USA Pokitaru particle-group callback. Walks the active ribbon blocks and
 * emits randomized particles from the oldest part of each ribbon.
 */
typedef struct {
    float remaining;
    float age;
    const struct RibbonStyle *style;
    int styleIndex;
    float position[3];
    float direction[3];
    float tangent[3];
    float spin;
} RibbonSample;

typedef struct {
    float start;
    unsigned char colorClass;
    unsigned char pad5[3];
    float baseJitter;
    char padC[4];
    float jitterSlope;
    char pad14[0x24 - 0x14];
} RibbonParameters;

struct RibbonStyle {
    char pad0[0x10];
    const RibbonParameters *parameters;
};

typedef struct RibbonBlock {
    struct RibbonBlock *next;
    struct RibbonBlock *previous;
    RibbonSample *samples;
    unsigned short first;
    unsigned short count;
} RibbonBlock;

extern int rand(void);
extern float sqrtf(float);
extern const float D_00217E88[3];
extern unsigned int D_0022B0A8[2];
extern void func_0E4C48(unsigned int type, float *position, float *direction,
                       unsigned int color, int options, int variant,
                       int channel, int flags, int source, int limit,
                       float width, float acceleration, float speed,
                       float lifetime, float drag, float rotation,
                       float opacity, float rotationSpeed);

void func_1DCCB8(RibbonBlock *group)
{
    RibbonBlock *block;

    for (block = group->previous; block != group; block = block->previous) {
        RibbonSample *sample = &block->samples[block->first];
        RibbonSample *end = sample + block->count;

        do {
            float elapsed = 1.0f - sample->remaining;

            if (!(elapsed < 0.8f) && rand() % 15 <= 1) {
                const RibbonParameters *parameters =
                    &sample->style->parameters[sample->styleIndex];
                float jitter = (elapsed - parameters->start) *
                               parameters->jitterSlope + parameters->baseJitter;
                float strength = (float)rand() * 0x1p-31f * 0.035f + 0.005f;
                float direction[4];
                float position[3];
                float length2;
                unsigned int colorClass;
                float halfJitter;
                float speed;

                direction[0] = sample->tangent[1] * sample->direction[2] -
                               sample->tangent[2] * sample->direction[1];
                direction[1] = sample->tangent[2] * sample->direction[0] -
                               sample->tangent[0] * sample->direction[2];
                direction[2] = sample->tangent[0] * sample->direction[1] -
                               sample->tangent[1] * sample->direction[0];
                direction[3] = 0.0f;
                length2 = direction[0] * direction[0] +
                          direction[1] * direction[1] +
                          direction[2] * direction[2];
                if (length2 < 0x1p-22f) {
                    direction[0] = D_00217E88[0];
                    direction[1] = D_00217E88[1];
                    direction[2] = D_00217E88[2];
                } else {
                    float scale = strength / sqrtf(length2);
                    direction[0] *= scale;
                    direction[1] *= scale;
                    direction[2] *= scale;
                }

                colorClass = parameters->colorClass != 128;
                halfJitter = jitter * 0.5f;
                position[0] = sample->position[0] +
                              ((float)rand() * 0x1p-31f * jitter - halfJitter);
                position[1] = sample->position[1];
                position[2] = sample->position[2] +
                              ((float)rand() * 0x1p-31f * jitter - halfJitter);
                speed = (float)rand() * 0x1p-31f * 0x1.100164p+4f + 0x1.00014ep+3f;
                func_0E4C48(1, position, direction, D_0022B0A8[colorClass],
                            3, 11, 1, 0, 0, -1, jitter * 0.7f, -0.0015f,
                            speed, 0x1.e00272p+2f, 0.02f, 0.0f, 1.0f, 0.0f);
            }
            ++sample;
        } while (sample != end);
    }
}

/* GNU EE divpad yields 952 of 1008 bytes. The first difference is at +0x0.
 * Revisit the original group-list iterator and temporary lifetimes through
 * the five random draws and the normalized-vector emission call.
 */
