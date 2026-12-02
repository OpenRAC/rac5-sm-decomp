/*
 * USA LEVEL_01.REL:0x008BB0. Advance a distance along the queued poses.
 *
 * The pinned GNU EE route restores the 0x120-byte frame. Register lifetimes
 * first differ in the prologue and the sqrtf fallback sites are displaced.
 * Reopen with the original lifetimes of the cursor's two distance calculations
 * and their shared square-root landing block.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Quat;

typedef struct {
    Quat rotation;
    Vec3 position;
    float yaw;
    float pitch;
    float radius;
} Pose;

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef union {
    Pose pose;
    Quadword blocks[3];
} PoseSlot;

typedef struct {
    Vec3 start_point;
    Vec3 end_point;
    char pad18[8];
    PoseSlot start_pose;
    PoseSlot end_pose;
    Vec3 start_sample;
    Vec3 end_sample;
    Vec3 sample_delta;
    float sample_length;
    float remaining_length;
    float fraction;
    float step;
    int steps_left;
} PoseCursor;

extern Vec3 D_00217E58;
extern void func_008128(Pose *out, float fraction, Pose *start, Pose *end);
extern float *func_123040(float *matrix, float *rotation);
extern void func_002188(float yaw, float pitch, float radius,
                        Vec3 *out, float *matrix, Vec3 *base);
extern float sqrtf(float x);

static __inline__ void copy_pose(PoseSlot *out, const PoseSlot *in)
{
    out->blocks[0] = in->blocks[0];
    out->blocks[1] = in->blocks[1];
    out->blocks[2] = in->blocks[2];
}

static __inline__ void copy_vec(Vec3 *out, const Vec3 *in)
{
    *out = *in;
}

static __inline__ void pose_point(Vec3 *out, float *matrix, Pose *pose, Vec3 *base)
{
    func_123040(matrix, &pose->rotation.x);
    func_002188(pose->yaw, pose->pitch, pose->radius, out, matrix, base);
}

static __inline__ void difference(Vec3 *out, const Vec3 *end, const Vec3 *start)
{
    out->x = end->x - start->x;
    out->y = end->y - start->y;
    out->z = end->z - start->z;
}

static __inline__ void add_vector(Vec3 *v, const Vec3 *add)
{
    v->x += add->x;
    v->y += add->y;
    v->z += add->z;
}

static __inline__ float length(const Vec3 *v)
{
    return sqrtf((v->x * v->x + v->y * v->y) + v->z * v->z);
}

static __inline__ void recalc_sample(PoseCursor *cursor, float *matrix)
{
    Vec3 local_start;
    Vec3 local_end;
    Vec3 direction;
    Vec3 translation;

    pose_point(&cursor->end_sample, matrix, &cursor->end_pose.pose,
               &cursor->end_pose.pose.position);
    difference(&cursor->sample_delta, &cursor->end_sample, &cursor->start_sample);
    pose_point(&local_start, matrix, &cursor->start_pose.pose, &D_00217E58);
    pose_point(&local_end, matrix, &cursor->end_pose.pose, &D_00217E58);
    difference(&direction, &local_end, &local_start);
    difference(&translation, &cursor->end_pose.pose.position, &cursor->start_pose.pose.position);
    add_vector(&direction, &translation);
    cursor->remaining_length = length(&direction);
    cursor->sample_length = cursor->remaining_length;
}

int func_008BB0(float distance, float samples_per_unit, PoseSlot *out,
                PoseCursor *cursor, PoseSlot *poses, int index, int count)
{
    int last = index + count - 1;
    PoseSlot *start = &poses[index];
    PoseSlot *end = &poses[(index + 1) & 0x7F];
    float matrix[12] __attribute__((aligned(16)));
    Vec3 local_start;
    Vec3 local_end;
    Vec3 direction;
    Vec3 translation;
    float residual;
    float segment_length;

    goto check_distance;

next_sample:
    cursor->fraction += cursor->step;
    copy_pose(&cursor->start_pose, &cursor->end_pose);
    copy_vec(&cursor->start_sample, &cursor->end_sample);
    func_008128(&cursor->end_pose.pose, cursor->fraction + cursor->step,
                &start->pose, &end->pose);
    recalc_sample(cursor, matrix);

check_distance:
    if (distance <= cursor->remaining_length) {
        float full_length = cursor->sample_length;
        cursor->remaining_length -= distance;
        if (full_length < 0.0001f) {
            copy_pose(out, end);
        } else {
            residual = cursor->remaining_length / full_length;
            func_008128(&out->pose,
                        cursor->fraction + cursor->step * (1.0f - residual),
                        &start->pose, &end->pose);
        }
        return index;
    }

    distance -= cursor->remaining_length;
    if (--cursor->steps_left != 0)
        goto next_sample;

    ++index;
    if (index == last) {
        copy_pose(out, end);
        return index;
    }

    copy_vec(&cursor->start_point, &cursor->end_point);
    end = &poses[(index + 1) & 0x7F];
    start = &poses[index & 0x7F];
    pose_point(&cursor->end_point, matrix, &end->pose, &end->pose.position);
    pose_point(&local_start, matrix, &start->pose, &D_00217E58);
    pose_point(&local_end, matrix, &end->pose, &D_00217E58);
    difference(&direction, &local_end, &local_start);
    difference(&translation, &end->pose.position, &start->pose.position);
    add_vector(&direction, &translation);
    segment_length = length(&direction);
    cursor->fraction = 0.0f;
    cursor->steps_left = (int)(segment_length * samples_per_unit) + 1;
    cursor->step = 1.0f / cursor->steps_left;
    copy_pose(&cursor->start_pose, start);
    copy_vec(&cursor->start_sample, &cursor->start_point);
    func_008128(&cursor->end_pose.pose, cursor->step, &start->pose, &end->pose);
    recalc_sample(cursor, matrix);
    goto check_distance;
}
