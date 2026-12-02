/* USA LEVEL_01.REL 0x02EB50, 580-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 616 bytes with 152 differing words,
 * first difference +0x0 in LEVEL_01.
 * Trace the float argument from 02F108 through 02E660 on the nonpositive-step
 * path, then recover the integration store order and sqrtf placement.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char flags, frames;
    char pad2[2];
    Vec3 velocity;
    char pad10[0x14];
    float response;
    Vec3 contact;
    float step;
} Motion;

typedef struct {
    float acceleration;
    char pad4[0x14];
    float stop_speed;
    float slide_factor;
    float contact_threshold;
    float step_threshold;
    int frame_limit;
    char pad2C[4];
    float base_response;
    char pad34[0x1c];
    float response_scale;
} MotionParams;

extern float fabsf(float);
extern void func_02E660(Motion *, MotionParams *, float);

void func_02EB50(Motion *motion, Vec3 *origin, MotionParams *params, float blend)
{
    Vec3 velocity;
    Vec3 position;
    float step = motion->step;
    float speed, scaled;

    if (0.0f < step)
        return;
    motion->flags |= 0x20;
    velocity = motion->velocity;
    position.x = origin->x + velocity.x * step;
    position.y = (origin->y + velocity.y * step) + (0.5f * params->acceleration * step) * step;
    position.z = origin->z + velocity.z * step;
    velocity.y += params->acceleration * step;
    origin->z = position.z;
    origin->x = position.x;
    origin->y = position.y;
    motion->velocity = velocity;
    func_02E660(motion, params, blend);

    if (!(params->contact_threshold < motion->contact.y) || !(step < params->step_threshold))
        motion->frames = 0;
    else
        motion->frames++;

    speed = __builtin_sqrtf((motion->velocity.x * motion->velocity.x +
                   motion->velocity.y * motion->velocity.y) +
                  motion->velocity.z * motion->velocity.z);
    if (speed < params->stop_speed) {
        motion->velocity.x = 0.0f;
        motion->flags |= 4;
        motion->velocity.z = 0.0f;
        motion->velocity.y = 0.0f;
        return;
    }
    if ((motion->flags & 2) == 0 &&
        !(speed * params->slide_factor < motion->velocity.y * motion->contact.y) &&
        motion->frames < params->frame_limit) {
        float base = params->base_response;
        motion->flags &= 0xe7;
        scaled = motion->velocity.y * params->response_scale;
        motion->response = ((base + scaled) + fabsf(scaled - base)) * 0.5f;
        return;
    }
    motion->flags |= 2;
    scaled = (motion->velocity.y + motion->velocity.y) * params->response_scale;
    motion->contact.x = 0.0f;
    motion->step = (scaled + fabsf(scaled)) * 0.5f;
    motion->contact.y = 1.0f;
    motion->contact.z = 0.0f;
}
