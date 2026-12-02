/*
 * USA LEVEL_01.REL:0x194DE8, gnu-ee-trial-divpad -O2 -G0.
 * 364/380 linked bytes, 90 differing words,
 * first difference at +0x4.
 * Reopen when evidence can review normalization write order and track the
 * FP values live across the collision calls.
 */

typedef struct { float x, y, z; } Vec3;

typedef struct {
    char pad00[0xF8];
    int table;
} StateOwner;

typedef struct {
    StateOwner *owner;
    char pad04[0xC];
    char work10[0x30];
    char work40[0xC];
    unsigned char index;
    char pad4D[3];
    int mode;
    float time;
    float scale;
} State;

typedef struct {
    char pad00[0x20];
    Vec3 direction;
    char pad2C[0x2C];
    State *state;
} Object;

typedef struct {
    char pad00[0x3C];
    int index;
} Config;

extern const float D_002248A8[][8];
extern unsigned int D_00208794;
extern Config *func_024628(int type, int table);
extern void func_1072A0(unsigned int flags, void *work, void *context,
                        void *target, int *parameters, Vec3 *direction);
extern float sqrtf(float value);

void func_194DE8(Object *object, void *target, float scale)
{
    State *state = object->state;
    Config *config = func_024628(13, state->owner->table);
    Vec3 direction;
    float length = object->direction.x * object->direction.x +
                   object->direction.y * object->direction.y +
                   object->direction.z * object->direction.z;

    if (length < 0.0000002384185791015625f) {
        direction.x = object->direction.x;
        direction.y = object->direction.y;
        direction.z = object->direction.z;
    } else {
        float inverse = 1.0f / sqrtf(length);

        direction.x = inverse * object->direction.x;
        direction.y = inverse * object->direction.y;
        direction.z = inverse * object->direction.z;
    }

    state->scale = scale;
    state->time = (scale / D_002248A8[state->index][config->index]) * 0.65f;
    func_1072A0(D_00208794, state->work10, state->work40, target,
                &state->mode, &direction);
}
