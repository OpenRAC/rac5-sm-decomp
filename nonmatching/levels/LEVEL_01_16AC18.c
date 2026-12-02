/* USA LEVEL_01.REL:0x16AC18, measured with gnu-ee-trial.
 * 588 of 580 bytes, 85 differing words, first at +0x08.
 * Recover the saved-register lifetimes and the rand call schedule.
 */
typedef struct Obj Obj;

typedef struct Class {
    char pad_00[0x20];
    int (*reaction)(float, Obj *, int, int, float *, float *, Obj *);
} Class;

typedef struct State {
    int kind;
    unsigned int handles[2];
    float delay[2];
    Obj *target;
    float speed;
    char pad_1C[8];
    float range;
} State;

struct Obj {
    char pad_00[0x30];
    float position[3];
    char pad_3C[4];
    Class *class_info;
    char pad_44[0x14];
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

extern void func_07C670(Obj *, int notify);
extern void func_0807B0(Obj *, float *position, int, int);
extern unsigned int func_01C3E8(Obj **, int, float *, int, int, int, int, float);
extern int func_015E60(Obj *);
extern int func_03C370(int kind, Obj *skip);
extern void func_16B678(Obj *, Obj *);
extern unsigned int *func_16B640(unsigned int handle);
extern int func_16B178(float *origin, float speed);
extern void func_16B070(unsigned int handle, float *position);
extern int rand(void);

void func_16AC18(Obj *obj)
{
    State *state = obj->state;
    union {
        float position[4];
        Obj *nearby[2];
    } scratch;

    if (obj->timer > 0.0f) {
        obj->timer -= 1.0f;
        if (obj->timer <= 0.0f) {
            func_07C670(obj, 1);
            return;
        }
    }
    if (state->target != 0) {
        if (state->target->flags & 6) {
            func_07C670(obj, 1);
            return;
        }
        func_0807B0(state->target, scratch.position, 0, 0);
        obj->position[0] = scratch.position[0];
        obj->position[1] = scratch.position[1];
        obj->position[2] = scratch.position[2];
    }

    if (state->range != 0.0f) {
        unsigned int count = func_01C3E8(scratch.nearby, 2, obj->position,
                                          0x129, 0x101, 2, 1, state->range);
        unsigned int i;

        for (i = 0; i < count; ++i) {
            Obj *other = scratch.nearby[i];

            if (other->class_info->reaction != 0 &&
                (!func_015E60(other) || func_03C370(scratch.nearby[i]->state->kind, obj)))
                func_16B678(obj, scratch.nearby[i]);
        }
    }

    {
        unsigned int i;

        for (i = 0; i < 2; ++i) {
            if (func_16B640(state->handles[i]) == 0) {
                state->delay[i] -= 1.0f;
                if (state->delay[i] <= 0.0f) {
                    state->handles[i] = func_16B178(obj->position, state->speed);
                    state->delay[i] = ((float)rand() * 7.0f) * 0x1p-31f;
                }
            }
            func_16B070(state->handles[i], obj->position);
        }
    }
}
