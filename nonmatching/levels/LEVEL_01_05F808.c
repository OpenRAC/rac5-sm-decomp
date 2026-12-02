/* USA LEVEL_01:0x05F808. Apply movement and the two timed position offsets. */
typedef struct { float x, y, z; } Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    float position_w;
    char pad40[0x174];
    Vec3 movement;
    float movement_w;
} MovementActor;

typedef struct {
    char pad00[0x10];
    Vec3 direction;
    char pad1C[0x10C];
    float step;
} MotionParameters;

extern MotionParameters D_00238F78;
extern float D_001F48CC;
extern int D_001F48D0;
extern int D_001F48D4;
extern Vec3 D_00239138;

void func_05F808(MovementActor *actor, const Vec3 *movement, float scale)
{
    float step;

    actor->movement.x = scale * movement->x;
    actor->movement.y = scale * movement->y;
    actor->movement.z = scale * movement->z;

    if (0.0f <= D_001F48CC) {
        actor->movement.x *= D_001F48CC;
        actor->movement.y *= D_001F48CC;
        actor->movement.z *= D_001F48CC;
        step = D_001F48CC * D_00238F78.step;
        actor->position.x += D_00238F78.direction.x * step;
        actor->position.y += D_00238F78.direction.y * step;
        actor->position.z += D_00238F78.direction.z * step;
        if (--D_001F48D0 <= 0)
            D_001F48CC = -1.0f;
    } else {
        step = D_00238F78.step;
        actor->position.x += D_00238F78.direction.x * step;
        actor->position.y += D_00238F78.direction.y * step;
        actor->position.z += D_00238F78.direction.z * step;
    }

    if ((float)D_001F48D4 > 0.0f) {
        actor->position.x += D_00239138.x;
        actor->position.y += D_00239138.y;
        actor->position.z += D_00239138.z;
        --D_001F48D4;
        if ((float)D_001F48D4 <= 0.0f)
            D_001F48D4 = -1;
    }

    actor->movement_w = 0.0f;
    actor->position.x += actor->movement.x;
    actor->position.y += actor->movement.y;
    actor->position.z += actor->movement.z;
    actor->position_w = 1.0f;
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 464 of 512 retail bytes.
 * First differing word at +0x4 (argument and address setup).
 * Recover the transition function's local timer source type and compare the old-value scheduling against its caller.
 */
