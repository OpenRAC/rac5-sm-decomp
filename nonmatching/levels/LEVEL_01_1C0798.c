/* USA TorsoShrapnel update. The LEVEL_01 body is 884 bytes.
 * GNU EE division-padding profile, -O2 -G0, gnu-ee-trial assembler.
 * The LEVEL_01 link is 892 bytes with 41 differing words, starting at
 * +0xF4 in the shared exit branch displacement. All nine named import
 * sites agree. Reopen with evidence for the final vector store order
 * and float lifetimes, plus reviewed local bindings and particle calls.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 velocity;
    float time_step;
    char pad_10[0x14];
    float emission_carry;
} ShrapnelMotion;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[9];
    unsigned char state;
    char pad_46[0x12];
    ShrapnelMotion *motion;
    char pad_5C[0x14];
    float lifetime;
} Shrapnel;

typedef struct {
    float spawn_radius;
    float fade_threshold;
} MotionPreset;

typedef struct ParticlePreset {
    int count_min;
    int count_max;
    float angle_min;
    float angle_max;
} ParticlePreset;

typedef struct TrailPreset TrailPreset;

extern MotionPreset D_00229288;
extern ParticlePreset D_002292C8;
extern TrailPreset D_003985A0;

extern int func_1CFF28(Shrapnel *shrapnel, ShrapnelMotion *motion,
                      MotionPreset *preset, float speed_scale);
extern void func_0E0030(Vec3 *position, Vec3 *direction, TrailPreset *preset,
                        float *emission_carry);
extern void func_0DC998(Vec3 *position, Vec3 *direction, ParticlePreset *preset,
                        void *context);
extern void func_0DC828(void *position, ParticlePreset *preset, void *context);
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ int Normalize(Vec3 *out, const Vec3 *in)
{
    float length_sq = in->x * in->x + in->y * in->y + in->z * in->z;
    float inverse;

    if (length_sq < 2.384185791015625e-7f)
        return 0;
    inverse = 1.0f / sqrtf(length_sq);
    out->x = inverse * in->x;
    out->y = inverse * in->y;
    out->z = inverse * in->z;
    return 1;
}

static __inline__ void ScaleAndAdd(Vec3 *direction, const Vec3 *position,
                                   float scale)
{
    direction->x *= scale;
    direction->y *= scale;
    direction->z *= scale;
    direction->x = position->x + direction->x;
    direction->y = position->y + direction->y;
    direction->z = position->z + direction->z;
}

void func_1C0798(Shrapnel *shrapnel)
{
    ShrapnelMotion *motion = shrapnel->motion;
    MotionPreset *preset = &D_00229288;
    Vec3 direction;

    func_1CFF28(shrapnel, motion, preset, 1.0f);
    if (shrapnel->state == 0) {
        if ((Normalize(&direction, &motion->velocity) & 0xFF) != 0) {
            func_0E0030(&shrapnel->position, &direction, &D_003985A0,
                        &motion->emission_carry);
            if (RandomUnit() <= 0.1666666716337204f) {
                direction.x = -direction.x;
                direction.y = -direction.y;
                direction.z = -direction.z;
                func_0DC998(&shrapnel->position, &direction, &D_002292C8, 0);
            }
        }
    } else if (preset->fade_threshold <= shrapnel->lifetime) {
        if (RandomUnit() <= 0.008333333767950535f) {
            float angle;
            float cosine;
            float sine;
            float radial;
            float offset;

            direction.z = (float)rand() * (2.0f / 2147483648.0f) - 1.0f;
            angle = (float)rand() * (6.2831854820251465f / 2147483648.0f) -
                    3.1415927410125732f;
            cosine = cosf(angle);
            sine = sqrtf(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            radial = sqrtf(1.0f - direction.z * direction.z);
            direction.y = sine * radial;
            direction.x = cosine * radial;

            offset = preset->spawn_radius;
            offset *= RandomUnit();
            ScaleAndAdd(&direction, &shrapnel->position, offset);
            func_0DC828(&direction, &D_002292C8, 0);
        }
    }
}
