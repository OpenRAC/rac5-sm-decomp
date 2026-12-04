/* USA LEVEL_16.REL:0x175378. */
typedef struct Vec {
    float x, y, z;
} Vec;

typedef struct Position {
    Vec point;
    float w;
} Position;

typedef struct Target {
    char pad00[0x64];
    unsigned int flags;
} Target;

typedef struct AimState {
    char pad00[0x14];
    Target *target;
    Vec direction;
    char pad24[4];
    float pitch;
    float yaw;
    unsigned short turn_index;
} AimState;

typedef struct Object {
    float basis[12];
    Position position;
    char pad40[0x18];
    AimState *aim;
} Object;

extern float sqrtf(float);
extern float atan2f(float, float);
extern void func_0732F8(Target *, Vec *, int, int);
extern void func_104A20(float, float, Object *);
extern void func_1043B8(Vec *, Object *, Vec *);
extern float D_001D8158[];
extern Vec D_001D8108;

static __inline__ void wrap_angle(float *angle)
{
    if (*angle > 3.1415927f)
        *angle -= 6.2831855f;
    if (*angle < -3.1415927f)
        *angle += 6.2831855f;
}

static __inline__ int steer(Object *object, AimState *aim, Vec *delta)
{
    float change, limit, negative_limit;
    float *selected;

    change = atan2f(delta->x, delta->z) - aim->yaw;
    wrap_angle(&change);
    if (!(change <= 1.5707964f) || change < -1.5707964f) {
        aim->target = 0;
        return 0;
    }
    limit = D_001D8158[aim->turn_index];
    negative_limit = -limit;
    selected = &negative_limit;
    if (negative_limit <= change) {
        selected = &limit;
        if (change <= limit)
            selected = &change;
    }
    change = *selected;
    aim->yaw += change;
    wrap_angle(&aim->yaw);

    change = atan2f(-delta->y, sqrtf(delta->x * delta->x + delta->z * delta->z)) -
             aim->pitch;
    wrap_angle(&change);
    limit *= 0.0f;
    negative_limit = -limit;
    selected = &negative_limit;
    if (negative_limit <= change)
        selected = limit < change ? &limit : &change;
    change = *selected;
    aim->pitch += change;
    wrap_angle(&aim->pitch);

    func_104A20(aim->yaw, aim->pitch, object);
    return 1;
}

void func_175378(Object *object)
{
    AimState *aim = object->aim;
    Position saved = object->position;
    Vec point;
    float length_sq;

    if (aim->target && (aim->target->flags & 6))
        aim->target = 0;
    if (aim->target) {
        func_0732F8(aim->target, &point, 0, 0);
        point.x -= object->position.point.x;
        point.y -= object->position.point.y;
        point.z -= object->position.point.z;
        if (steer(object, aim, &point)) {
            object->position.point.x = 0.0f;
            object->position.w = 1.0f;
            object->position.point.y = 0.0f;
            object->position.point.z = 0.0f;
            object->position = saved;
        }
    }
    point = D_001D8108;
    func_1043B8(&aim->direction, object, &point);
    length_sq = aim->direction.x * aim->direction.x + aim->direction.y * aim->direction.y +
                aim->direction.z * aim->direction.z;
    if (length_sq >= 2.3841858e-7f) {
        float factor = 1.0f / sqrtf(length_sq);

        aim->direction.x *= factor;
        aim->direction.y *= factor;
        aim->direction.z *= factor;
    }
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 1260/1268 bytes and 242 differing words. First difference at +0x4.
 * Recover the original save and restore sequence for the translation and the turn-limit lifetime.
 */
