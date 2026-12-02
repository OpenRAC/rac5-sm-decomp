/* USA LEVEL_01.REL 0x030CF8, 816-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 768 bytes with 201 differing words,
 * first difference +0x0 in LEVEL_01.
 * Revisit the delta and probe stack aggregates against the accepted 0300D8 and
 * 013878 controls, then place the sqrtf fallback at its original offset.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad[0x20];
    Vec4 forward;
    Vec4 position;
} Obj;

typedef struct {
    float x, z, velocity_x, velocity_z;
    char pad[8];
    char *context;
} Move;

typedef struct {
    char pad[0xc];
    float turn;
} MoveParams;

extern float sqrtf(float);
extern int func_1C49D0(char *, char *);
extern void func_0300D8(float, char *, char *, float *, unsigned long);
extern int func_031B80(unsigned char *, float *);
extern void func_013878(Obj *, float *, float *, float *, float *);
extern int func_0309E0(unsigned char *, float *, int, float);
extern int func_07CE40(char *);
extern void func_07CD28(Obj *, unsigned int, float, int, int, float);

int func_030CF8(float max_dot, Move *move, Obj *obj, MoveParams *params, int anim)
{
    Vec4 delta, target;
    Vec3 probe;
    float length, step, inverse;
    int result;

    if (move->context != 0) {
        delta = obj->position;
        if (func_1C49D0(move->context, (char *)&delta)) {
            float x = move->x;
            float z = move->z;

            move->x = delta.x;
            move->z = delta.z;
            func_0300D8(0.2f, (char *)move, (char *)obj, (float *)params, 0);
            move->x = x;
            move->z = z;
            return 0;
        }
    }

    delta.x = move->x - obj->position.x;
    delta.z = move->z - obj->position.z;
    length = delta.x * delta.x + delta.z * delta.z;
    if (length < 0x1p-22f) {
        length = 0.0f;
    } else {
        length = sqrtf(length);
        inverse = 1.0f / length;
        delta.x *= inverse;
        delta.z *= inverse;
    }
    target.x = move->x;
    target.y = obj->position.y;
    target.z = move->z;
    target.w = 1.0f;
    delta.y = 0.0f;
    step = 0.2f <= length ? 0.2f : length;
    probe.x = obj->position.x + delta.x * step;
    probe.y = obj->position.y + delta.y * step;
    probe.z = obj->position.z + delta.z * step;

    result = func_031B80((unsigned char *)move, &probe.x);
    if (result == 0) {
        func_013878(obj, &move->velocity_x, &move->velocity_z, &delta.x, &params->turn);
        return 1;
    }
    if (result == 2 && func_0309E0((unsigned char *)move, &target.x, 0, 0.75f))
        return 1;
    if (func_07CE40((char *)obj) != anim) {
        if (0.2f < length &&
            obj->forward.x * delta.x + obj->forward.y * delta.y +
                obj->forward.z * delta.z < max_dot) {
            func_013878(obj, &move->velocity_x, &move->velocity_z, &delta.x, &params->turn);
            return 0;
        }
        func_07CD28(obj, anim, 0.15f, 0, 1, 0.0f);
    }
    return 0;
}
