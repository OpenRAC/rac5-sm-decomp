/* RAC5 role
 * Symbol: func_0DEBC0
 * Name: EmitParticleList
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: medium
 * Behavior: Creates a group of particles from a list of positions and
 *   velocities. Every particle gets its position, its velocity and a random
 *   starting angle with the sine and cosine of its spin; the values shared by
 *   the group are stored after the loop.
 * Evidence: func_097B28 is the particle emit function: it returns the first
 *   particle and the number that could be created. The wrapper at
 *   LEVEL_01:0x1DB800 calls this body. The visual effect that uses it is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0DEBC0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0DEBC0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float sine;
    float cosine;
} Rotation;

typedef struct {
    Rotation rotation_00[2];
    char pad_10[0x18];
    Vec3 velocity_28;
    Vec3 position_34;
} Unit;

typedef struct {
    char pad_00[4];
    float field_04;
    float spin_08;
    int field_0C;
} Settings;

typedef struct {
    Settings *settings_00;
    Vec3 *positions_04;
    Vec4 *velocities_08;
    int field_0C;
} Source;

typedef struct {
    char pad_00[0x14];
    int field_14;
    int field_18;
    int field_1C;
    int field_20;
    float field_24;
    int field_28;
    int field_2C;
    Settings *settings_30;
} Group;

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern Unit *func_097B28(int *count, Group *group, int requested);

static inline float Sqrt(float value)
{
    return sqrtf(value);
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.656612873077392578125e-10f * range + low;
}

static inline void GetSineCosine(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_0DEBC0(Group *group, Source *source, int count)
{
    Settings *settings = source->settings_00;

    while (count > 0) {
        int emitted = -1;
        Unit *units = func_097B28(&emitted, group, count);
        int i;

        if (emitted <= 0)
            break;
        for (i = 0; i < emitted; i++) {
            Copy(&units[i].position_34, &source->positions_04[i]);
            Copy(&units[i].velocity_28, (Vec3 *)&source->velocities_08[i]);
            GetSineCosine(RandomRange(-3.1415927f, 3.1415927f), &units[i].rotation_00[0].sine, &units[i].rotation_00[0].cosine);
            GetSineCosine(settings->spin_08, &units[i].rotation_00[1].sine, &units[i].rotation_00[1].cosine);
        }
        count -= emitted;
    }
    group->field_14 = 0;
    group->settings_30 = source->settings_00;
    group->field_1C = settings->field_0C;
    group->field_2C = source->field_0C;
    group->field_20 = 0;
    group->field_18 = 0;
    group->field_28 = 0;
    group->field_24 = settings->field_04;
}
