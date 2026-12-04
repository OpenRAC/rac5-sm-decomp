/* LEVEL_15/21:0x1133E8 advances the movement and updates its transformed pose. */

/* USA LEVEL_15 and LEVEL_21, gnu-ee-trial-divpad.
 * 636 of 656 linked bytes in length, 156 differing words.
 * First differing word at body offset 0x8.
 * Reopen when further source evidence is available. Check the transform component loads and the previous-position address across the first helper call.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct {
    char pad00[0x50];
    float speedLimit, acceleration;
    char pad58[0x10];
    float distanceStep;
    char pad6C[0x4];
    float effectScale;
} Config;

typedef struct {
    char pad00[0x8];
    Vec3 heading;
    float distance;
    float speed;
    float remaining;
    char pad20[0x5C];
    Transform basis;
    Transform local;
    Transform output;
    unsigned char flags;
    unsigned char lasting;
    char pad10E[0x12A];
    Vec3 target;
    float scale;
    char pad248[0x4];
    int counter;
    float turn;
    Config * config;
    char pad258[0x74];
    float amount;
} Object;

extern Transform D_002F3D98;
extern void func_0E5BB8(Vec3 *, float *, Vec3 *, float, float);
extern void func_0EB9C8(Vec3 *, Vec3 *, Vec3 *, Vec3 *, Vec3 *);
extern float sqrtf(float);
extern void func_0EABF0(Vec3 *, Transform *, Vec3 *);
extern void func_0EC3A0(float *, float *, float *);
extern void func_0ECE10(int, float *, float, float, float);

void func_1133E8(Object *object)
{
    Config *config = object->config;
    Transform *world = &D_002F3D98;
    Vec3 offset, point, delta;
    float speed, squared, scale;

    object->distance += config->distanceStep;
    offset.x = object->distance * object->heading.x;
    offset.y = object->distance * object->heading.y;
    offset.z = object->distance * object->heading.z;
    func_0EABF0(&point, world, &offset);

    delta.x = point.x - object->output.position.x;
    delta.y = point.y - object->output.position.y;
    delta.z = point.z - object->output.position.z;
    squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (!(squared < 2.384185791015625e-7f)) {
        float inv = 1.0f / sqrtf(squared);
        object->target.x = inv * delta.x;
        object->target.y = inv * delta.y;
        object->target.z = inv * delta.z;
    }
    func_0E5BB8(&object->basis.axis[2], &object->turn, &object->target, 0.1666666716337204f, 0.8464816808700562f);
    func_0EB9C8(&object->basis.axis[0], &object->basis.axis[1],
                &object->basis.axis[2], &world->axis[1], &object->basis.axis[0]);

    speed = object->speed + config->acceleration;
    object->speed = (speed + config->speedLimit - __builtin_fabsf(config->speedLimit - speed)) * 0.5f;
    speed = object->speed;
    object->basis.position.x += object->basis.axis[2].x * speed;
    object->basis.position.y += object->basis.axis[2].y * speed;
    object->basis.position.z += object->basis.axis[2].z * speed;
    object->amount = object->speed * config->effectScale;
    func_0EC3A0((float *)&object->output, (float *)&object->local,
                (float *)&object->basis);
    scale = object->scale;
    func_0ECE10(0, (float *)&object->output, scale, scale, scale);
    object->remaining -= 1.0f;
    if (!(object->lasting & 2) || object->remaining < 0.0f) {
        object->counter = 0;
        object->flags |= 1;
    }
}
