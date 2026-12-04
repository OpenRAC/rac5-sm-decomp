/*
 * USA LEVEL_24:199C00, 836 bytes. GNU EE trial compiler and assembler.
 * The strict link emits 852 bytes and differs by 192 words starting at +0x00.
 * Reopen when the phase-specific references into the placement and collision
 * records establish the original lifetimes and base address calculations.
 */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Entry {
    char pad00[0xC];
    int flag0C, flag10, flag14;
    char pad18[0x1C];
} Entry;

typedef struct Class {
    char pad00[4];
    Entry *entries;
    char pad08[0x37];
    unsigned char mode;
} Class;

typedef struct State {
    unsigned short slot;
    unsigned char pad02;
    unsigned char group;
    void *bounds;
    char pad08[4];
    unsigned int phase;
    unsigned char active;
} State;

typedef struct Placement {
    void *transform;
} Placement;

typedef struct Object {
    char pad00[0x40];
    Class *class_data;
    unsigned char index;
    char pad45[0xF];
    Placement *placement;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
} Object;

typedef struct BoundsGroup {
    char pad00[0x68];
} BoundsGroup;

extern const unsigned char D_00201040[];
extern BoundsGroup D_001FB5F8[];

extern int func_07E278(void *transform, const void *point);
extern char *func_127FB0(int key);
extern void func_0AED38(void *arg0, void *arg1, void *arg2, void *arg3);
extern int func_0AE8C8(void);
extern void func_08E658(BoundsGroup *group, unsigned int index);
extern int func_07C030(void *min, void *max, void *bounds);
extern void func_08E070(BoundsGroup *group, State *state, Vec4 *min, Vec4 *max,
                        unsigned int flags);
extern void func_077238(Object *object, float time, unsigned int index);
extern int func_0771B0(char *object, int flag);
extern void func_077408(Object *object, unsigned int index, float x,
                        int a, int b, float y);

void func_199C00(Object *object)
{
    State *state = object->state;

    if (func_07E278(object->placement->transform, D_00201040 + 0x30) == 0)
        return;

    func_0AED38((void *)1, func_127FB0(0x2D3), 0, 0);
    if (func_0AE8C8() == 1) {
        if (++state->phase >= 11)
            state->phase = 0;
        if (state->phase == 10) {
            if (state->active) {
                BoundsGroup *group = &D_001FB5F8[state->group];

                if (state->slot != 0xFFFF)
                    func_08E658(group, state->slot);
                state->slot = 0xFFFF;
                state->active = 0;
            }
        } else if (state->phase == 0) {
            Vec4 min, max;
            Entry *entry = &object->class_data->entries[object->index];
            unsigned int flags = (object->flags & 0x1420) | 1;

            if (entry->flag0C)
                flags |= 0x80;
            if (entry->flag10)
                flags |= 0x100;
            if (entry->flag14)
                flags |= 0x200;
            if (object->class_data->mode == 1)
                flags |= 0x800;
            if (object->flags & 8)
                flags |= 0x400;
            flags |= 0x4010;

            if (func_07C030(&min, &max, state->bounds)) {
                state->group = (max.x - min.x > 8.0f || max.z - min.z > 8.0f);
                func_08E070(&D_001FB5F8[state->group], state, &min, &max, flags);
                state->active = 1;
                func_077238(object, 0.0f, state->phase);
            }
        }
        return;
    }

    switch (state->phase) {
    case 2:
        if (func_0771B0((char *)object, 0)) {
            state->phase = 3;
            func_077408(object, 3, 0.1f, 0, 1, 0.0f);
            object->timer = 0.0f;
        }
        break;
    case 3:
        object->timer += 1.0f;
        if (object->timer > 15.0f) {
            state->phase = 4;
            func_077408(object, 4, 0.1f, 0, 1, 0.0f);
            object->timer = 0.0f;
        }
        break;
    case 4:
        if (func_0771B0((char *)object, 0)) {
            state->phase = 5;
            func_077408(object, 5, 0.1f, 0, 1, 0.0f);
        }
        break;
    case 7:
        if (func_0771B0((char *)object, 0)) {
            state->phase = 8;
            func_077408(object, 8, 0.1f, 0, 1, 0.0f);
        }
        break;
    default:
        object->timer = 0.0f;
        break;
    }
}
