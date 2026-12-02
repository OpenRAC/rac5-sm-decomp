/* USA LEVEL_01.REL:0x008558, 1624 retail bytes.
 * Pinned GNU EE emits 1280 bytes with 405 differing words starting at 0x0.
 * This candidate traces the rail segment and subdivision calculation.
 * Confirm the pose snapshot and buffer lifetimes before retrying the loop layout.
 */
typedef unsigned int Quadword __attribute__((mode(TI), aligned(16)));

typedef struct {
    float x, y, z;
} Vec3;

typedef union {
    struct {
        float rotation[4];
        Vec3 position;
        float yaw;
        float pitch;
        float radius;
    } fields;
    Quadword blocks[3];
} Pose;

typedef struct {
    Vec3 previous_endpoint;
    Vec3 endpoint;
    unsigned char pad18[8];
    Pose previous_sample;
    Pose sample;
    Vec3 previous_point;
    Vec3 point;
    unsigned char pad98[0x10];
    float length;
    float fraction;
    float increment;
    int remaining;
} Track;

extern Vec3 D_00217E58;
extern void func_008128(Pose *out, float fraction, Pose *first, Pose *second);
extern float *func_123040(float *matrix, float *rotation);
extern void func_002188(float yaw, float pitch, float radius, Vec3 *point,
                        float *matrix, Vec3 *base);
extern float sqrtf(float value);

static __inline__ void CopyPose(Pose *out, const Pose *in)
{
    out->blocks[0] = in->blocks[0];
    out->blocks[1] = in->blocks[1];
    out->blocks[2] = in->blocks[2];
}

static __inline__ void Project(Vec3 *point, float *matrix, Pose *pose, Vec3 *base)
{
    func_123040(matrix, pose->fields.rotation);
    func_002188(pose->fields.yaw, pose->fields.pitch, pose->fields.radius,
                point, matrix, base);
}

static __inline__ float SegmentLength(const Vec3 *a, const Vec3 *b,
                                      const Pose *first, const Pose *second)
{
    float x = (b->x - a->x) + (second->fields.position.x - first->fields.position.x);
    float y = (b->y - a->y) + (second->fields.position.y - first->fields.position.y);
    float z = (b->z - a->z) + (second->fields.position.z - first->fields.position.z);

    return sqrtf(x * x + y * y + z * z);
}

float func_008558(float resolution, const Track *track, Pose *poses, int first,
                  int count)
{
    int index = first;
    int last = first + count - 1;
    Pose earlier, later;
    Pose *start = &poses[first];
    Pose *end = &poses[(first + 1) & 127];
    Vec3 endpoint = track->endpoint;
    Vec3 point = track->point;
    Vec3 a, b;
    float matrix[12];
    float length = 0.0f;
    float fraction = track->fraction;
    float increment = track->increment;
    int left = track->remaining - 1;

    CopyPose(&later, &track->sample);
    length += track->length;
    for (;;) {
        while (left != 0) {
            fraction += increment;
            CopyPose(&earlier, &later);
            func_008128(&later, fraction + increment, start, end);
            Project(&point, matrix, &later, &later.fields.position);
            Project(&a, matrix, &earlier, &D_00217E58);
            Project(&b, matrix, &later, &D_00217E58);
            length += SegmentLength(&a, &b, &earlier, &later);
            --left;
        }
        if (++index == last)
            break;

        start = &poses[index & 127];
        end = &poses[(index + 1) & 127];
        Project(&endpoint, matrix, end, &end->fields.position);
        Project(&a, matrix, start, &D_00217E58);
        Project(&b, matrix, end, &D_00217E58);
        left = (int)(SegmentLength(&a, &b, start, end) * resolution) + 1;
        CopyPose(&earlier, start);

        fraction = 0.0f;
        increment = 1.0f / (float)left;
        func_008128(&later, increment, start, end);
        Project(&point, matrix, &later, &later.fields.position);
        Project(&a, matrix, &earlier, &D_00217E58);
        Project(&b, matrix, &later, &D_00217E58);
        length += SegmentLength(&a, &b, &earlier, &later);
        --left;
    }
    return length;
}
