typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 velocity;
    char pad0c[0x18];
    float accumulator;
} ShrapnelState;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3c[9];
    unsigned char mode;
    char pad46[0x12];
    ShrapnelState *state;
    char pad5c[0x14];
    float lifetime;
} ShrapnelObject;

typedef struct ParticleRecord ParticleRecord;
typedef struct ShrapnelBurst ShrapnelBurst;

extern const float PARTICLE_OPTIONS[];
extern const ParticleRecord PARTICLE_EMITTER;
extern ShrapnelBurst PARTICLE_BURST;

extern int UPDATE_PARTICLE_STATE(void *object, void *state,
                       const void *parameters, float scale);
extern void ACCUMULATE_PARTICLE_BURST(const Vec3 *position, const Vec3 *direction,
                        const ShrapnelBurst *burst, float *accumulator);
extern void EMIT_BURST(const void *position, const void *direction,
                        const ParticleRecord *particles, int context);
extern void EMIT_RADIUS_SAMPLE(const void *position, const ParticleRecord *particles,
                        int context);
extern float sqrtf(float x);
extern float cosf(float x);
extern int rand(void);

static __inline__ unsigned char normalize(Vec3 *out, const Vec3 *in)
{
    float lengthSquared = in->x * in->x + in->y * in->y + in->z * in->z;

    if (lengthSquared < (1.0f / 4194304.0f))
        return 0;
    {
        float scale = 1.0f / sqrtf(lengthSquared);

        out->x = scale * in->x;
        out->y = scale * in->y;
        out->z = scale * in->z;
    }
    return 1;
}

static __inline__ void offset_sample(Vec3 *sample, const Vec3 *position, float distance)
{
    sample->x = position->x + sample->x * distance;
    sample->y = position->y + sample->y * distance;
    sample->z = position->z + sample->z * distance;
}
