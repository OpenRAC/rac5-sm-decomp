/*
 * USA LEVEL_01:0x1A3928. Spawns a spark using the supplied direction or an
 * optional randomized deflection in the source actor's up frame.
 *
 * The LEVEL_01 trial links 688 of 700 bytes. The first difference is +0x00.
 * Recover the frame layout for the three intermediate vectors before retrying.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad00[0x10];
    Vec3 up;
} ActorFrame;

typedef struct {
    unsigned char pad00[0xF8];
    int gadgetSet;
} Owner;

typedef struct {
    Owner *owner;
} SparkState;

typedef struct {
    unsigned char pad00[0x58];
    SparkState *state;
} Actor;

typedef struct {
    unsigned char pad00[0x3C];
    int level;
} Gadget;

extern int func_024628(int slot, int set);
extern char *func_03B410(char *owner);
extern Actor *func_1A3FB0(float scale, Vec3 *position, Vec3 *direction, int level, int mode);
extern int rand(void);
extern float cosf(float angle);
extern float sinf(float angle);
extern float sqrtf(float value);

void func_1A3928(Actor *actor, Vec3 *position, Vec3 *direction, int mode)
{
    SparkState *state = actor->state;
    Owner *owner = state->owner;
    const Gadget *gadget = (Gadget *)func_024628(0xF, owner->gadgetSet);
    Vec3 aim;
    Actor *spark;

    if (mode == 0 && (rand() >> 30) != 0) {
        const ActorFrame *frame = (ActorFrame *)func_03B410((char *)state->owner);
        float sample = (float)rand() * 4.6566128730773926e-10f;
        float angle = (sample + sample) * 3.141592741f;
        float along = cosf(angle);
        float across = sinf(angle);
        Vec3 source = *direction;
        float lengthSquared;

        if (along < 0.0f) {
            along = -along;
        }
        along *= 3.0f;
        across *= 3.0f;
        aim.x = source.x * 10.0f + along * frame->up.x
              + (source.y * frame->up.z - source.z * frame->up.y) * across;
        aim.y = source.y * 10.0f + along * frame->up.y
              + (source.z * frame->up.x - source.x * frame->up.z) * across;
        aim.z = source.z * 10.0f + along * frame->up.z
              + (source.x * frame->up.y - source.y * frame->up.x) * across;
        lengthSquared = aim.x * aim.x + aim.y * aim.y + aim.z * aim.z;
        if (lengthSquared < 2.384185791015625e-7f) {
            aim = source;
        } else {
            float inverse = 1.0f / sqrtf(lengthSquared);
            aim.x *= inverse;
            aim.y *= inverse;
            aim.z *= inverse;
        }
    } else {
        aim = *direction;
    }

    spark = func_1A3FB0(0.8000000715255737f, position, &aim, gadget->level, mode);
    if (spark != 0) {
        spark->state->owner = owner;
    }
}
