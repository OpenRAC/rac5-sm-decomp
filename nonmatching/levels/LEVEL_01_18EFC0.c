/*
 * USA LEVEL_01.REL:0x18EFC0, gnu-ee-trial-divpad -O2 -G0.
 * 396/404 linked bytes, 82 differing words,
 * first difference at +0x38.
 * Reopen when evidence can resolve short-field load ownership and the
 * shared tail of the status branches.
 */

typedef struct {
    char pad00[0x4F8];
    unsigned char index;
    char pad4F9[3];
    unsigned char last;
} State;

typedef struct Object {
    char pad00[0x20];
    float facing[3];
    char pad2C[4];
    float position[3];
    char pad3C[0x18];
    struct Object **table;
    State *state;
} Object;

extern int func_18EF60(unsigned char *object);
extern long long func_1908A0(Object *object);
extern char *func_01A2D0(void);
extern float sqrtf(float value);

int func_18EFC0(Object *object)
{
    State *state = object->state;
    Object **table = object->table;
    int status = func_18EF60((unsigned char *)object);
    unsigned int index = state->index;
    Object *other = table[0x98 / 4 + index];
    const float *target;
    float delta[3];
    float length_squared;
    float inverse;
    float dot;

    if (status != 1)
        return status;

    if (state->last == 0) {
        if (index == 2 || index == 11) {
            state->last = status;
            return 10;
        }
        if (other != 0 && func_1908A0(other) != 0) {
            state->last = status;
            return 7;
        }
    }

    target = (const float *)func_01A2D0();
    delta[0] = target[0] - object->position[0];
    delta[1] = 0.0f;
    delta[2] = target[2] - object->position[2];
    length_squared = delta[0] * delta[0] + delta[2] * delta[2];
    if (!(length_squared < 0.0000002384185791015625f)) {
        inverse = 1.0f / sqrtf(length_squared);
        delta[0] *= inverse;
        delta[2] *= inverse;
    }
    dot = delta[0] * object->facing[0] + delta[2] * object->facing[2];
    return dot >= 0.8f ? 1 : 4;
}
