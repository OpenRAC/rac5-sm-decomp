/* USA LEVEL_01.REL:0x007BE0. pinned links 1404 of 1352 bytes.
 * 346 differing words, first at +0x0. No matching credit.
 * Reconcile the quaternion output and basis pointers with the local forwarding wrapper.
 */

typedef struct {
    float q[4];
    float x, y, z;
    float yaw;
    float pitch;
    float distance;
    char reserved[8];
} CameraSample;

typedef struct {
    char reserved[0x40];
    unsigned long flags;
    char reserved_48[0x0c];
    float basis[9];
    float offset_x;
    char reserved_7c[0x10];
    float offset_y;
    char reserved_90[0x10];
    float yaw;
    char reserved_a4[0x10];
    float pitch;
    char reserved_b8[0x14];
    float distance;
    char reserved_d0[4];
    float scale;
    char reserved_d8[0x94];
    float position[3];
    char reserved_178[0x88];
    float old_height;
    char reserved_204[0xb0];
    float blend_threshold;
    char reserved_2b8[8];
    float new_height;
    float pitch_bias;
    char reserved_2c8[0x1e8];
    CameraSample samples[128];
    int first;
    int count;
} CameraState;

extern CameraState *D_001EF254;
extern void func_123090(float *, const float *);
extern float atan2f(float, float);

static __inline__ float wrap_angle(float yaw)
{
    if (yaw > 3.1415927f) {
        yaw -= 6.2831855f;
    } else if (yaw < -3.1415927f) {
        yaw += 6.2831855f;
    }
    return yaw;
}

void func_007BE0(void)
{
    float rotation[4];
    CameraState *camera;
    CameraSample *sample;
    float x, y, z;
    float floor;
    float blend;
    float distance;
    float pitch;
    float height;
    int i, pass;

    func_123090(rotation, D_001EF254->basis);
    camera = D_001EF254;
    x = camera->position[0] + camera->basis[3] * 0.3f;
    y = camera->position[1] + camera->basis[4] * 0.3f;
    z = camera->position[2] + camera->basis[5] * 0.3f;
    floor = camera->blend_threshold * camera->scale;
    distance = camera->distance * camera->scale;
    blend = (distance - floor) / (1.0f - floor);
    if (blend <= 0.0f) {
        blend = 0.0f;
    }

    pitch = atan2f((camera->offset_y - 0.3f) * distance +
                       camera->pitch_bias * (1.0f - blend),
                   camera->offset_x * distance);
    camera = D_001EF254;
    camera->yaw = wrap_angle(camera->yaw);
    pitch = camera->pitch - pitch;
    pitch = (pitch - 1.4922565f) + __builtin_fabsf(pitch + 1.4922565f);

    if (camera->count > 127) {
        --camera->count;
        camera->first = (camera->first + 1) & 127;
        camera->flags |= 0x80ul;
    }
    i = camera->count++;
    sample = &camera->samples[(camera->first + i) & 127];
    sample->q[0] = rotation[0];
    sample->q[1] = rotation[1];
    sample->q[2] = rotation[2];
    sample->q[3] = rotation[3];
    sample->x = x;
    sample->y = y;
    sample->z = z;
    sample->yaw = camera->yaw;
    sample->pitch = (pitch + 2.984513f - __builtin_fabsf(2.984513f - pitch)) * 0.25f;
    sample->distance = camera->distance;

    height = (camera->new_height - camera->old_height) * (1.0f - blend);
    sample->x += camera->basis[3] * height;
    sample->y += camera->basis[4] * height;
    sample->z += camera->basis[5] * height;
    if (camera->count < 4) {
        return;
    }

    for (pass = 0; pass < 3; ++pass) {
        CameraSample previous = camera->samples[(camera->first + 1) & 127];
        for (i = camera->first + 2; i < camera->first + camera->count - 1; ++i) {
            CameraSample *current = &camera->samples[i & 127];
            const CameraSample *next = &camera->samples[(i + 1) & 127];
            float yaw = current->yaw;
            float before = wrap_angle(previous.yaw - yaw);
            float after = wrap_angle(next->yaw - yaw);
            float final_yaw = wrap_angle((before + yaw + after + yaw) * 0.25f + yaw * 0.5f);
            float sx = previous.x + next->x;
            float sy = previous.y + next->y;
            float sz = previous.z + next->z;
            float sp = previous.pitch + next->pitch;
            float sd = previous.distance + next->distance;

            previous = *current;
            current->x = sx * 0.25f + current->x * 0.5f;
            current->y = sy * 0.25f + current->y * 0.5f;
            current->z = sz * 0.25f + current->z * 0.5f;
            current->distance = sd * 0.25f + current->distance * 0.5f;
            current->yaw = final_yaw;
            current->pitch = sp * 0.25f + current->pitch * 0.5f;
        }
    }
}
