/* RAC5 role
 * Symbol: func_1C3F30
 * Name: UpdateShrapnelTrail
 * Kind: descriptive
 * Subsystem: Moby / Shrapnel
 * Confidence: high
 * Behavior: Advances the fragment through func_1885E0. While the byte at
 *   +0x45 is 0 and the fragment is moving, passes its position and unit
 *   velocity to func_0CF678 with a running accumulator, and about one time in
 *   six emits one particle against the direction of travel. Once the byte is
 *   set, and while the remaining life is at least the second parameter, a 1 in
 *   120 chance per call starts a particle burst at a random point within the
 *   first parameter's radius.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   lists this code as the update callback of TrainingBotShrapnel at LEVEL_01
 *   0x1C3F30 and of TorsoShrapnel at LEVEL_01 0x1C0798. func_0CBFD8 emits one
 *   particle from a record and func_0CBE68 a random number of them. The frame
 *   time argument and the result of func_1885E0 are not used; what func_0CF678
 *   does with the accumulator is not documented yet.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x17E238
 */

/* TrainingBotShrapnel update at 0x1C3F30 in USA LEVEL_01.REL.
 * The qualified divpad route links all 884 bytes and nine named imports.
 * The default route links 860 bytes and first differs at +0x04.
 * Reopen after reviewing the caller contracts and the class-specific data
 * bindings for the TorsoShrapnel comparison placements.
 */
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

extern const float D_001D8AD8[];
extern const ParticleRecord D_001D8B18;
extern ShrapnelBurst D_002E5B60;

extern int func_1885E0(void *object, void *state,
                       const void *parameters, float scale);
extern void func_0CF678(const Vec3 *position, const Vec3 *direction,
                        const ShrapnelBurst *burst, float *accumulator);
extern void func_0CBFD8(const void *position, const void *direction,
                        const ParticleRecord *particles, int context);
extern void func_0CBE68(const void *position, const ParticleRecord *particles,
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

void func_1C3F30(ShrapnelObject *object, float frameDelta)
{
    ShrapnelState *state = object->state;
    Vec3 sample;

    (void)frameDelta;
    func_1885E0(object, state, D_001D8AD8, 1.0f);
    if (object->mode == 0) {
        if (normalize(&sample, &state->velocity)) {
            func_0CF678(&object->position, &sample, &D_002E5B60, &state->accumulator);
            if ((float)rand() * (1.0f / 2147483648.0f) <= 0.19999999f) {
                sample.x = -sample.x;
                sample.y = -sample.y;
                sample.z = -sample.z;
                func_0CBFD8(&object->position, &sample, &D_001D8B18, 0);
            }
        }
    } else if (D_001D8AD8[1] <= object->lifetime) {
        const float randScale = 1.0f / 2147483648.0f;

        if ((float)rand() * randScale <= (1.0f / 100.0f)) {
            float angle;
            float cosine;
            float sine;
            float xy;
            float distance;

            sample.z = (float)rand() * (2.0f * randScale) - 1.0f;
            angle = (float)rand() * (6.2831855f * randScale) - 3.1415927f;
            cosine = cosf(angle);
            sine = sqrtf(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            xy = sqrtf(1.0f - sample.z * sample.z);
            sample.x = cosine * xy;
            sample.y = sine * xy;
            distance = D_001D8AD8[0];
            distance *= (float)rand() * randScale;
            offset_sample(&sample, &object->position, distance);
            func_0CBE68(&sample, &D_001D8B18, 0);
        }
    }
}
