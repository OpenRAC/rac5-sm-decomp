/* RAC5 role
 * Symbol: func_007C48
 * Name: RecordCameraSample
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Adds the current camera pose to a ring of 128 samples, dropping
 *   the oldest one and setting a flag when the ring is full. A sample holds
 *   the orientation as a quaternion, a position derived from the camera target
 *   and up axis, the yaw wrapped to the range from minus pi to pi, a tilt
 *   limited to about 1.49 radians and the distance. With at least four samples
 *   stored it then smooths the ring three times: position, yaw, tilt and
 *   distance of every inner sample become one half of the old value plus one
 *   quarter of each neighbor.
 * Evidence: func_1343A8 forwards to the accepted function at 0x123788, which
 *   converts a rotation matrix to a quaternion. The accepted camera update
 *   LEVEL_01_002E28 calls this function right after the obstruction loop, and
 *   the ring fields lie in the camera record behind D_00237DD4 at 0x4B0,
 *   0x1CB0 and 0x1CB4.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x007C48; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x007C48 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    Quat rotation;
    Vec3 pos;
    float yaw;
    float tilt;
    float distance;
    float pad28[2];
} __attribute__((aligned(16))) Sample;

typedef struct {
    char pad00[0x40];
    unsigned long flags;
    char pad48[0xC];
    Vec3 axes[3];
    float f78;
    char pad7C[0x10];
    float f8C;
    char pad90[0x10];
    float yaw;
    char padA4[0x10];
    float fB4;
    char padB8[0x14];
    float distance;
    char padD0[4];
    float fD4;
    char padD8[0x94];
    Vec3 target;
    char pad178[0x88];
    float f200;
    char pad204[0xB0];
    float f2B4;
    char pad2B8[8];
    float f2C0;
    float f2C4;
    char pad2C8[0x1E8];
    Sample samples[128];
    int first;
    int count;
} Camera;

extern Camera *D_00237DD4[1];

extern float atan2f(float y, float x);
extern void func_1343A8(Quat *out, const Vec3 *axes);

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float s)
{
    d->x = a->x + b->x * s;
    d->y = a->y + b->y * s;
    d->z = a->z + b->z * s;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline const float *MaxRef(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static inline float Max(float a, float b)
{
    return *MaxRef(&a, &b);
}

static inline float WrapAngle(float a)
{
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;
    return a;
}

static inline float NearAngle(float a, float reference)
{
    return WrapAngle(a - reference) + reference;
}

static inline float ClampSymmetric(float v, float limit)
{
    float t = v - limit + __builtin_fabsf(v + limit);

    return (t + limit * 2.0f - __builtin_fabsf(limit * 2.0f - t)) * 0.25f;
}

static inline Sample *AddSample(const Quat *rotation, const Vec3 *pos, float yaw, float tilt, float distance)
{
    Sample *sample;
    int index;

    if (D_00237DD4[0]->count >= 128) {
        D_00237DD4[0]->count--;
        D_00237DD4[0]->first = (D_00237DD4[0]->first + 1) & 127;
        D_00237DD4[0]->flags |= 0x80;
    }
    index = (D_00237DD4[0]->first + D_00237DD4[0]->count) & 127;
    D_00237DD4[0]->count++;
    sample = &D_00237DD4[0]->samples[index];
    sample->rotation = *rotation;
    sample->pos = *pos;
    sample->yaw = yaw;
    sample->tilt = tilt;
    sample->distance = distance;
    return sample;
}

void func_007C48(void)
{
    Quat rotation;
    Vec3 pos;
    float keep, reach, height, blend, angle;
    Sample *sample;
    int i;

    func_1343A8(&rotation, D_00237DD4[0]->axes);
    AddScaled(&pos, &D_00237DD4[0]->target, &D_00237DD4[0]->axes[1], 0.3f);
    reach = D_00237DD4[0]->distance * D_00237DD4[0]->fD4;
    keep = D_00237DD4[0]->f2B4 * D_00237DD4[0]->fD4;
    height = D_00237DD4[0]->f8C - 0.3f;
    blend = 1.0f - Max((reach - keep) / (1.0f - keep), 0.0f);
    angle = atan2f(height * reach + D_00237DD4[0]->f2C4 * blend, D_00237DD4[0]->f78 * reach);
    D_00237DD4[0]->yaw = WrapAngle(D_00237DD4[0]->yaw);
    sample = AddSample(&rotation, &pos, D_00237DD4[0]->yaw, ClampSymmetric(D_00237DD4[0]->fB4 - angle, 1.4922565f), D_00237DD4[0]->distance);
    AddScaled(&sample->pos, &sample->pos, &D_00237DD4[0]->axes[1], (D_00237DD4[0]->f2C0 - D_00237DD4[0]->f200) * blend);
    if (D_00237DD4[0]->count >= 4) {
        for (i = 0; i < 3; i++) {
            Sample previous;
            int k, last;

            previous = *(D_00237DD4[0]->samples + ((D_00237DD4[0]->first + 1) & 127));
            last = D_00237DD4[0]->first + D_00237DD4[0]->count - 1;
            for (k = D_00237DD4[0]->first + 2; k < last; k++) {
                Sample *current = &D_00237DD4[0]->samples[k & 127];
                Sample *next = &D_00237DD4[0]->samples[(k + 1) & 127];
                Vec3 mean;
                float before, after, yaw, tilt, distance;

                yaw = current->yaw;
                before = NearAngle(previous.yaw, yaw);
                after = NearAngle(next->yaw, yaw);
                mean.x = (previous.pos.x + next->pos.x) * 0.25f + current->pos.x * 0.5f;
                mean.y = (previous.pos.y + next->pos.y) * 0.25f + current->pos.y * 0.5f;
                mean.z = (previous.pos.z + next->pos.z) * 0.25f + current->pos.z * 0.5f;
                yaw = WrapAngle((before + after) * 0.25f + yaw * 0.5f);
                tilt = (previous.tilt + next->tilt) * 0.25f + current->tilt * 0.5f;
                distance = (previous.distance + next->distance) * 0.25f + current->distance * 0.5f;
                previous = *current;
                Copy(&current->pos, &mean);
                current->yaw = yaw;
                current->tilt = tilt;
                current->distance = distance;
            }
        }
    }
}
