/* LEVEL_01.REL:0x1658B0. Dispatch two damage queries along an object's up axis. */
typedef struct Obj Obj;

typedef struct {
    char pad00[0x20];
    int (*damage)(Obj *target, int element, int hit_class, float *position,
                  float amount, float *direction, Obj *source);
} Class;

typedef struct {
    char pad00[4];
    float distance;
} State;

struct Obj {
    char pad00[0x10];
    float up[3];
    char pad1c[0x14];
    float position[3];
    char pad3c[4];
    Class *class_entry;
    char pad44[0x14];
    State *state;
};

typedef struct {
    int kind;
    float amount;
    int element;
    int hit_class;
} DamageInfo;

extern DamageInfo D_00218D58[];
extern int func_01C3E8(Obj **out, int limit, float *center, int a, int b,
                       int c, int d, float radius);
extern float sqrtf(float value);

static inline void CenterAt(float *center, const Obj *obj, float distance)
{
    center[0] = obj->position[0] + obj->up[0] * distance;
    center[1] = obj->position[1] + obj->up[1] * distance;
    center[2] = obj->position[2] + obj->up[2] * distance;
}

static inline void DispatchDamage(Obj *source, Obj *target, float *position,
                                  float *direction)
{
    const DamageInfo *damage = &D_00218D58[244];
    float length_squared, amount;

    if (target->class_entry->damage == 0)
        return;

    position[0] = target->position[0];
    position[1] = target->position[1];
    position[2] = target->position[2];
    direction[0] = position[0] - source->position[0];
    direction[1] = position[1] - source->position[1];
    direction[2] = position[2] - source->position[2];
    length_squared = direction[0] * direction[0] + direction[1] * direction[1]
                     + direction[2] * direction[2];
    if (!(length_squared < 2.384185791015625e-7f)) {
        float inv_length = 1.0f / sqrtf(length_squared);
        direction[0] *= inv_length;
        direction[1] *= inv_length;
        direction[2] *= inv_length;
    }

    if (target->class_entry->damage == 0)
        return;

    switch (damage->kind) {
    case 0:
    case 1:
        amount = damage->amount;
        break;
    case 2:
        amount = damage->amount * 0.5f;
        break;
    default:
        amount = damage->amount;
        break;
    }
    target->class_entry->damage(target, damage->element, damage->hit_class,
                                position, amount, direction, source);
}

void func_1658B0(Obj *obj)
{
    State *state = obj->state;
    Obj *hits[16];
    float first_center[3], second_center[3];
    float first_position[3], second_position[3];
    float first_direction[3], second_direction[3];
    float radius = state->distance * 0.117f + 0.0f;
    unsigned int i, count;

    CenterAt(first_center, obj, radius);
    count = func_01C3E8(hits, 16, first_center, 0x129, 0x101, 0x36, 1, radius);
    for (i = 0; i < count; ++i)
        DispatchDamage(obj, hits[i], first_position, first_direction);

    CenterAt(second_center, obj, state->distance * 0.55f + 0.0f);
    count = func_01C3E8(hits, 16, second_center, 0x129, 0x101, 0x36, 1, radius);
    for (i = 0; i < count; ++i)
        DispatchDamage(obj, hits[i], second_position, second_direction);
}

/* Isolated link at LEVEL_01.REL 0x1658B0 with gnu-ee-trial-divpad / gnu-ee-trial:
 * 1068 of 1108 bytes, 268 differing words, first at +0x0.
 * Recover the original stack layout and paired loops against the typed damage
 * dispatcher control, then prove the local damage-table bindings at all 13
 * sites.
 */
