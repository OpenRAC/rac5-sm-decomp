/* The divpad build produces 304 of 308 bytes and first differs at
   +0x04 in both placements. Recover the vector and magnitude subobjects
   and the shared magnitude store before retrying the import at +0xE0. */

typedef struct {
    float x;
    float z;
} HorizontalVector;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0xB4];
    float axial_speed;
    char padB8[8];
    float transverse_speed;
    HorizontalVector transverse_direction;
} Motion;

typedef struct {
    char pad00[0x20];
    Vec3 axis;
    char pad2C[0x2C];
    Motion *motion;
} Actor;

extern float sqrtf(float value);

void func_1DD3D8(Actor *actor, void *event, const HorizontalVector *impulse,
                 const HorizontalVector *point, int mode)
{
    Motion *motion = actor->motion;
    HorizontalVector *direction = &motion->transverse_direction;
    HorizontalVector transverse;
    float axial;
    float speed;
    float length_squared;

    axial = impulse->x * actor->axis.x + actor->axis.z * impulse->z;
    motion->axial_speed += axial;
    axial = -axial;
    transverse.x = impulse->x + actor->axis.x * axial;
    transverse.z = impulse->z + actor->axis.z * axial;

    speed = motion->transverse_speed;
    direction->x = transverse.x + direction->x * speed;
    direction->z = transverse.z + direction->z * speed;
    length_squared = direction->x * direction->x + direction->z * direction->z;

    speed = 0.0f;
    if (!(length_squared < 2.384185791015625e-7f)) {
        float inverse;

        speed = sqrtf(length_squared);
        inverse = 1.0f / speed;
        direction->x = inverse * direction->x;
        direction->z = inverse * direction->z;
    }
    motion->transverse_speed = speed;
}
