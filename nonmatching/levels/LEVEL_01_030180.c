/* USA LEVEL_01.REL:0x030180. gnu-ee-trial-divpad links 876 of 920 bytes.
 * 216 differing words, first at +0x0. No matching credit.
 * Resolve the flags and float forwarding at the local wrappers before auditing stack vectors.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char reserved[0x30];
    Vec4 position;
} Actor;

typedef struct Volume Volume;
typedef struct Wall Wall;

typedef struct {
    float x;
    float z;
    float x_speed;
    float z_speed;
    Volume *volume;
    Wall *wall;
    void *trigger;
    char reserved_1c[8];
    float height_offset;
    unsigned char ticks;
    unsigned char mode;
    unsigned char check_height;
} Motion;

typedef struct {
    char reserved[0x0c];
    float spring[3];
    char reserved_18[8];
    float check_period;
    float height_limit;
} MotionParams;

extern float sqrtf(float);
extern int func_02F968(Motion *, float *, Vec4 *);
extern int func_084890(Volume *, float *);
extern int func_014058(Vec4 *, float *, int, float);
extern void func_031740(char *);
extern void func_013878(Actor *, float *, float *, float *, float *);
extern int func_031760(Motion *, float *, float *, MotionParams *, unsigned long);

int func_030180(Motion *motion, Actor *actor, const float *delta,
                MotionParams *params, unsigned long flags, float amount)
{
    float contact[2];
    float normal[3];
    float height;
    float distance;
    float step_distance;
    float inverse;
    Vec4 saved;
    Vec4 *position = &actor->position;
    int within = func_02F968(motion, contact, position);

    normal[0] = contact[0] - position->x;
    normal[1] = 0.0f;
    normal[2] = contact[1] - position->z;
    distance = sqrtf(normal[0] * normal[0] + normal[2] * normal[2]);
    step_distance = sqrtf(delta[0] * delta[0] + delta[2] * delta[2]);
    if (within && distance <= step_distance + 0.15f) {
        float old_x = position->x;
        float old_z = position->z;
        position->x = motion->x;
        position->z = motion->z;
        if (!(flags & 1) && motion->volume != 0) {
            func_084890(motion->volume, &position->x);
        }
        if (motion->mode != 3 && !func_014058(position, 0, 1, 0.2f)) {
            position->x = old_x;
            position->z = old_z;
        }
        return 0;
    }

    saved.x = position->x;
    saved.y = position->y;
    saved.z = position->z;
    saved.w = position->w;
    position->x += delta[0];
    position->y += delta[1];
    position->z += delta[2];
    within = 1;
    if (!(flags & 1) && motion->volume != 0) {
        within = func_084890(motion->volume, &position->x);
    }

    if (motion->mode != 3 && !func_014058(position, &height, 1, amount)) {
        float difference;
        position->x = saved.x;
        position->w = saved.w;
        position->y = saved.y;
        position->z = saved.z;
        difference = position->y - height;
        if (motion->check_height && 0.0f < difference &&
            difference < params->height_limit) {
            motion->height_offset = 0.0f;
            motion->mode = 1;
            return 4;
        }
        return 2;
    }

    inverse = 1.0f / distance;
    normal[2] *= inverse;
    normal[0] *= inverse;
    normal[1] *= inverse;
    if (motion->trigger != 0 && !(flags & 2)) {
        func_031740((char *)motion);
    }
    func_013878(actor, &motion->x_speed, &motion->z_speed, normal, params->spring);
    if (!within) {
        return 2;
    }
    if (motion->check_height && 0.0f < params->check_period) {
        return func_031760(motion, &position->x, normal, params, flags);
    }
    return 1;
}
