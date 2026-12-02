/*
 * USA LEVEL_01:0x1B0C00. Plays the local effect and dispatches the selected
 * damage recipe to nearby targets, then records and forwards their responses.
 *
 * The LEVEL_01 trial links 660 of 708 bytes. The first difference is +0x04.
 * Compare the result-routing and work-vector lifetimes with the accepted class-response wrapper.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object Object;
typedef struct Voice Voice;

typedef int (*Response)(float strength, Object *target, int element, int hitClass,
                        const Vec3 *point, const Vec3 *direction, Object *source);

typedef struct {
    unsigned char pad00[0x20];
    Response respond;
} Class;

typedef struct {
    char *recipient;
    unsigned char pad04[0x0C];
    float radius;
    unsigned char pad14[0x10];
    int recipe;
} State;

struct Object {
    unsigned char pad00[0x30];
    Vec3 position;
    unsigned char pad3C[4];
    Class *type;
    unsigned char pad44[0x14];
    State *state;
};

typedef struct {
    unsigned char pad00[0x14];
    float parameter[4];
} Sound;

typedef struct {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

extern DamageInfo D_00218D58[];
extern float sqrtf(float value);
extern float func_1B0978(float radius);
extern void func_0EF930(unsigned int index, float *position);
extern unsigned int func_024238(unsigned int index);
extern void func_0809D0(Object *object, int sound, Voice **handle, int loop,
                        int flags, int bit1, unsigned char priority, int bit0,
                        float a, float b, float c, float d);
extern unsigned int func_01C3E8(Object **out, int capacity, Vec3 *position,
                               int mask, int kind, int group, int sorted, float radius);
extern int func_015D88(char *record, int wanted, char *target, int mode);
extern long long func_074128(Object *object);
extern void func_074340(int a0, int a1, int a2, int a3, float f12);

void func_1B0C00(Object *object)
{
    Object *nearby[32];
    const Sound *sound;
    State *state;
    unsigned int i, count;
    float radius;

    func_0EF930(7, &object->position.x);
    sound = (const Sound *)func_024238(3);
    if (sound != 0) {
        func_0809D0(object, (int)sound, 0, 0, 0, 0, 0, 1,
                    sound->parameter[0], sound->parameter[1],
                    sound->parameter[2], sound->parameter[3]);
    }
    state = object->state;
    radius = func_1B0978(state->radius);
    count = func_01C3E8(nearby, 32, &object->position, 0x129, 0x101, 0x36, 1, radius);
    for (i = 0; i < count; i++) {
        Object *target = nearby[i];
        if (target->type->respond != 0) {
            Vec3 point, direction;
            float squared;
            Response respond;
            int result = -1;
            int event = 0;
            char *recipient = 0;

            point.x = target->position.x;
            point.y = target->position.y;
            point.z = target->position.z;
            direction.x = point.x - object->position.x;
            direction.y = point.y - object->position.y;
            direction.z = point.z - object->position.z;
            squared = direction.x * direction.x + direction.y * direction.y
                      + direction.z * direction.z;
            if (!(squared < 2.384185791015625e-7f)) {
                float inverse = 1.0f / sqrtf(squared);
                direction.x *= inverse;
                direction.y *= inverse;
                direction.z *= inverse;
            }
            respond = target->type->respond;
            if (respond != 0) {
                const DamageInfo *recipe = &D_00218D58[state->recipe];
                float damage = recipe->damage;
                if (recipe->kind == 2) {
                    damage *= 0.5f;
                }
                result = respond(damage, target, recipe->element, recipe->hitClass,
                                 &point, &direction, object);
            }
            if (state->recipe != 0xFB) {
                event = 10;
                recipient = object->state->recipient;
            }
            if (event != 0 && recipient != 0) {
                func_015D88(recipient, event, (char *)target, result);
            }
            if (func_074128(object) != 0) {
                func_074340((int)object, 0x52, event, (int)recipient, 0.0f);
            }
        }
    }
}
