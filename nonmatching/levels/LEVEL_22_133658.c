/* Skyboard particle update shared by Kalidon and Challax.
 *
 * Pinned link measurement pending.
 * Keeps both random draws, frame-parity sample and all three mode paths.
 * Reopen with a pinned link and paired bindings for the five local helpers
 * and frame counter.
 */
typedef struct {
    float x, y, z, w;
} SkyboardVec4;

typedef struct {
    SkyboardVec4 x_axis, y_axis, z_axis, position;
} SkyboardMatrix;

typedef struct {
    unsigned char enabled;
    unsigned char mode;
} SkyboardParticleState;

typedef struct {
    unsigned char reserved_00[0x54];
    SkyboardParticleState *particles;
} SkyboardParticleActor;

typedef struct {
    SkyboardVec4 position;
    SkyboardVec4 direction;
} SkyboardParticleSample;

extern unsigned int D_00153338;
extern int rand(void);
extern float cosf(float angle);
extern float func_06F888(SkyboardParticleActor *actor, SkyboardMatrix *pose,
                         int joint);
extern void func_133130(SkyboardParticleActor *actor, float *offset,
                        SkyboardVec4 *position);
extern void func_1332B0(SkyboardParticleActor *actor, float *offset,
                        SkyboardVec4 *position);
extern void func_1334A8(SkyboardParticleActor *actor, float *offset,
                        SkyboardVec4 *position);
extern void func_132FA8(SkyboardParticleActor *actor, float *offset,
                        SkyboardVec4 *position);

void func_133658(SkyboardParticleActor *actor)
{
    SkyboardParticleState *particles = actor->particles;
    SkyboardMatrix pose;
    SkyboardParticleSample first;
    SkyboardParticleSample second;
    SkyboardParticleSample *sample;
    float offset[3];
    float scale;
    float inclination;
    float azimuth;
    float x, y, radius;

    if (particles->enabled == 0)
        return;

    scale = particles->mode ? 0.05f : 0.02f;
    inclination = (float)rand() * 9.313225746154785e-10f - 1.0f;
    azimuth = (float)rand() * 2.925836239953128e-9f - 3.1415927f;
    x = cosf(azimuth);
    y = __builtin_sqrtf(1.0f - x * x);
    if (azimuth < 0.0f)
        y = -y;
    radius = __builtin_sqrtf(1.0f - inclination * inclination);

    offset[0] = x * radius * scale;
    offset[1] = y * radius * scale;
    offset[2] = inclination * scale;

    func_06F888(actor, &pose, 7);
    first.position = pose.position;
    first.direction.x = pose.z_axis.x;
    first.direction.y = pose.z_axis.z;
    first.direction.z = -pose.z_axis.y;
    first.direction.w = pose.z_axis.w;

    func_06F888(actor, &pose, 9);
    second.position = pose.position;
    second.direction.x = pose.z_axis.x;
    second.direction.y = pose.z_axis.z;
    second.direction.z = -pose.z_axis.y;
    second.direction.w = pose.z_axis.w;

    sample = (D_00153338 & 1) ? &first : &second;
    offset[0] += sample->position.x;
    offset[1] += sample->position.y;
    offset[2] += sample->position.z;

    if (particles->mode == 2) {
        func_133130(actor, offset, &sample->direction);
        func_1332B0(actor, offset, &sample->direction);
    } else if (particles->mode == 1) {
        func_1334A8(actor, offset, &sample->direction);
    } else {
        func_132FA8(actor, offset, &sample->direction);
    }
}
