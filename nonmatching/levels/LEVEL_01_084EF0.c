/* USA LEVEL_01:0x084EF0. Draw a sample in the selected emitter shape. */
typedef struct { float x, y, z; } SamplePoint;
typedef struct { float m[16]; } SampleMatrix;

typedef struct {
    char pad00[4];
    SampleMatrix transform;
    char pad44[0x44];
    unsigned char shape;
} SampleEmitter;

extern int rand(void);
extern float sinf(float);
extern float cosf(float);
extern void func_125E78(SamplePoint *out, const SampleMatrix *matrix,
                        const SamplePoint *local);

static inline float random_unit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

void func_084EF0(SampleEmitter *emitter, SamplePoint *out)
{
    const float pi = 3.1415927410125732421875f;
    SamplePoint local;

    /* The dispatcher leaves the sample unwritten for an unknown mode. */
    switch (emitter->shape) {
    case 0:
        local.x = random_unit() * 2.0f - 1.0f;
        local.y = random_unit() * 2.0f - 1.0f;
        local.z = random_unit() * 2.0f - 1.0f;
        break;
    case 1: {
        float radius = random_unit() + 0.0f;
        float azimuth = random_unit() * (2.0f * pi) + 0.0f;
        float polar = random_unit() * pi + 0.0f;
        float sin_polar = sinf(polar);

        local.x = radius * cosf(azimuth) * sin_polar;
        local.y = radius * cosf(polar);
        local.z = radius * sinf(azimuth) * sin_polar;
        break;
    }
    case 2: {
        float radius = random_unit() + 0.0f;
        float angle = random_unit() * (2.0f * pi) + 0.0f;

        local.x = radius * cosf(angle);
        local.y = random_unit() * 2.0f - 1.0f;
        local.z = radius * sinf(angle);
        break;
    }
    }
    func_125E78(out, &emitter->transform, &local);
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 620 of 628 retail bytes.
 * First differing word at +0x14 (GPR/FPR save order).
 * Trace mode initialization and the order of random range scale and offset operations in each case.
 */
