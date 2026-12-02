/* Rykan V, pinned: 884/892 bytes, first difference +0x0.
 * Reconcile the f12 distance in 1BFBB8 and 027530, then recover the distinct scratch lifetimes in the two fallback paths.
 */

typedef struct {
    float side[4];
    char pad10[0x20];
    float position[4];
    char pad40[0x14];
    void *probe;
    unsigned char *state;
} Object;

extern int func_083710(char *object);
extern void func_0835F8(void *object, unsigned int pose, float blend, int a, int b, float offset);
extern int rand(void);
extern int func_031200(void *probe, float *position, int check);
extern char *func_01ACB0(void);
extern int func_1BFBB8(Object *object, float *position, float *direction, float distance);

static inline float DirectionToPlayer(float direction[2], const float point[3])
{
    const float *player = (const float *)func_01ACB0();
    float length;
    float inverse;

    direction[0] = player[0] - point[0];
    direction[1] = player[2] - point[2];
    length = direction[0] * direction[0] + direction[1] * direction[1];
    if (length < 2.3841858e-7f)
        return 0.0f;
    length = __builtin_sqrtf(length);
    inverse = 1.0f / length;
    direction[0] *= inverse;
    direction[1] *= inverse;
    return length;
}

void func_1BFCB8(Object *object)
{
    float preferred[4];
    float alternate[4];
    float direction[2];
    unsigned char *state = object->state;
    float *probe = (float *)object->probe;
    unsigned int side;
    float sign;
    float distance;
    int preferredValid;

    state[0x92] = 0x5A;
    if (func_083710((char *)object) != 11)
        func_0835F8(object, 11, 0.15f, 0, 1, 0.0f);

    side = state[0x93] ? (unsigned char)(state[0x93] - 1) : (rand() >> 30) != 0;
    sign = (float)((int)side * 2 - 1);
    preferred[0] = object->position[0] + object->side[0] * sign;
    preferred[1] = object->position[1] + object->side[1] * sign;
    preferred[2] = object->position[2] + object->side[2] * sign;
    preferred[3] = 1.0f;
    preferredValid = func_031200(probe, preferred, 1);
    if (preferredValid) {
        distance = DirectionToPlayer(direction, preferred);
        if ((unsigned char)func_1BFBB8(object, preferred, direction, distance)) {
            probe[0] = preferred[0];
            probe[1] = preferred[2];
            state[0x93] = side + 1;
            return;
        }
    }

    sign = -sign;
    alternate[0] = object->position[0] + object->side[0] * sign;
    alternate[1] = object->position[1] + object->side[1] * sign;
    alternate[2] = object->position[2] + object->side[2] * sign;
    if (func_031200(probe, alternate, 1)) {
        distance = DirectionToPlayer(direction, alternate);
        if ((unsigned char)func_1BFBB8(object, alternate, direction, distance)) {
            probe[0] = alternate[0];
            probe[1] = alternate[2];
            state[0x93] = side == 0 ? 2 : 1;
            return;
        }
    }

    if (preferredValid) {
        probe[0] = preferred[0];
        probe[1] = preferred[2];
    } else {
        probe[0] = alternate[0];
        probe[1] = alternate[2];
    }
    state[0x93] = side + 1;
}
