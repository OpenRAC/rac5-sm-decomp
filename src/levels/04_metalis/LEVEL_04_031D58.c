/* RAC5 role
 * Symbol: func_031D58
 * Name: DriveActor
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Changes the stored speed from the throttle: forward throttle
 *   accelerates up to the configured maximum, reverse throttle first brakes to
 *   zero and then accelerates backwards to the reverse limit, and zero
 *   throttle lets drag bring the speed to zero. It then lets func_032D58 turn
 *   the object toward the first float argument and moves the object along its
 *   forward vector. A side push, when it is not almost zero, also moves the
 *   object in x and z and is reduced by the configured decay without going
 *   below zero.
 * Evidence: All limits and rates come from the third argument, and the
 *   forward vector and position are the rows at 0x20 and 0x30 of the object.
 *   The turning step is inferred from the parameters func_032D58 reads.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x031D58; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x031D58 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Motion {
    float speed_00;
    float unknown_04;
    float unknown_08;
    float push_0C;
    float push_x_10;
    float push_z_14;
} Motion;

typedef struct Object {
    char pad_00[0x20];
    Vec3 forward_20;
    float pad_2C;
    Vec3 position_30;
} Object;

typedef struct Tuning {
    float max_speed_00;
    float max_reverse_04;
    float unknown_08;
    float acceleration_0C;
    float reverse_10;
    float brake_14;
    float drag_18;
    float decay_1C;
} Tuning;

extern void func_032D58(Motion *motion, Object *object, Tuning *tuning, float steer);

static __inline__ float *Min(float *a, float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float *Max(float *a, float *b)
{
    return *b < *a ? a : b;
}

static __inline__ int IsZero(float value)
{
    return __builtin_fabsf(value) <= 0.00001f;
}

static __inline__ void Advance(Vec3 *position, Vec3 *direction, float distance)
{
    position->x += direction->x * distance;
    position->y += direction->y * distance;
    position->z += direction->z * distance;
}

void func_031D58(Motion *motion, Object *object, Tuning *tuning, float steer, float throttle)
{
    if (throttle > 0.0f) {
        float next = motion->speed_00 + tuning->acceleration_0C * throttle;

        motion->speed_00 = *Min(&next, &tuning->max_speed_00);
    } else if (throttle < 0.0f) {
        if (motion->speed_00 > 0.0f) {
            float next = motion->speed_00 + throttle * tuning->brake_14;
            float limit = 0.0f;

            motion->speed_00 = *Max(&next, &limit);
        } else {
            float next = motion->speed_00 + throttle * tuning->reverse_10;
            float limit = -tuning->max_reverse_04;

            motion->speed_00 = *Max(&next, &limit);
        }
    } else if (motion->speed_00 > 0.0f) {
        float next = motion->speed_00 - tuning->drag_18;
        float limit = 0.0f;

        motion->speed_00 = *Max(&next, &limit);
    } else if (motion->speed_00 < 0.0f) {
        float next = motion->speed_00 + tuning->drag_18;
        float limit = 0.0f;

        motion->speed_00 = *Min(&next, &limit);
    }
    func_032D58(motion, object, tuning, steer);
    Advance(&object->position_30, &object->forward_20, motion->speed_00);
    if (!(unsigned char)IsZero(motion->push_0C)) {
        float push = motion->push_0C;
        Vec3 *position = &object->position_30;

        position->x += motion->push_x_10 * push;
        position->z += motion->push_z_14 * push;
        {
            float limit = 0.0f;
            float next = motion->push_0C - tuning->decay_1C;

            motion->push_0C = *Max(&limit, &next);
        }
    }
}
