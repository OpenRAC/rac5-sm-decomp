/* LEVEL_15/21:0x102D78 advances the movement and updates its transformed pose. */

/* USA LEVEL_15 and LEVEL_21, gnu-ee-trial-divpad.
 * 640 of 660 linked bytes in length, 154 differing words.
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
    char pad00[0x14];
    float speedLimit, acceleration;
    char pad1C[0xC];
    float distanceStep;
    char pad2C[0x4];
    float effectScale;
} Config;

typedef struct {
    char pad00[0x8];
    Vec3 heading;
    float distance;
    float speed;
    float remaining;
    char pad20[0x40];
    Transform basis;
    Transform local;
    Transform output;
    unsigned char flags;
    unsigned char lasting;
    char padF2[0x12A];
    Vec3 target;
    float scale;
    char pad22C[0x4];
    int counter;
    char pad234[0x4];
    float turn;
    Config * config;
    char pad240[0x214];
    float amount;
} Object;

extern Transform D_002F3D98;
extern void func_0E5BB8(Vec3 *, float *, Vec3 *, float, float);
extern void func_0EB9C8(Vec3 *, Vec3 *, Vec3 *, Vec3 *, Vec3 *);
extern float sqrtf(float);
extern void func_0EABF0(Vec3 *, Transform *, Vec3 *);
extern void func_0EC3A0(float *, float *, float *);
extern void func_0ECE10(int, float *, float, float, float);
extern float D_002ECF08;

void func_102D78(Object *object)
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
    func_0E5BB8(&object->basis.axis[2], &object->turn, &object->target, 0.3333333432674408f, D_002ECF08);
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
