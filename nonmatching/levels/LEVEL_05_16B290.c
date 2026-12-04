/* USA LEVEL_05 0x16B290, pinned / gnu-ee-trial, -O2 -G0.
 * 1172/1172 linked bytes, 287 differing words from the entry frame.
 * Resolve predicate and effect contracts, then recover the dispatcher frame. */

typedef struct {
    unsigned char pad_00[0x2C];
    void *path;
} Config;

typedef struct {
    unsigned char pad_00[0x18];
    float height;
    unsigned char pad_1C[0x74];
    unsigned char index;
} State;

typedef struct {
    unsigned char pad_00[0x20];
    float axis[4];
    float position[4];
    unsigned char pad_40[6];
    unsigned char step;
    unsigned char pad_47[0xD];
    Config *config;
    State *state;
    unsigned char pad_5C[0x14];
    float timer;
} Object;

typedef struct {
    unsigned char pad_00[0x14];
    float height;
} HeightSource;

typedef struct {
    float duration;
    unsigned char pad_04[0xC];
} EffectVariant;

extern HeightSource *D_002213DC;
extern EffectVariant D_00208D00[];
extern int D_002096F0;
extern unsigned char D_001F6A50[];

extern int func_16BD30(Object *);
extern void func_16A9E8(Object *, int);
extern void func_16BC90(Object *, float *);
extern int func_15FCA0(void *, unsigned int);
extern void func_16BD60(Object *, int);
extern void *func_0198F0(void);
extern int func_01EBC0(float *, float *, const float *, unsigned int, int, float);
extern void func_07A398(Object *, unsigned int, float, int, int, float);
extern void func_16AEA0(Object *, void *, float, float);
extern float func_16B780(Object *, float *, void *);
extern int func_07A140(Object *, int);
extern float func_07A118(Object *);
extern int func_014AE8(Object *, float, float, float);
extern int func_0270A8(void);
extern int func_019A48(int, int, float *, float *, Object *, float, float);
extern float func_025C08(void);

void func_16B290(Object *object)
{
    Config *config = object->config;
    State *state = object->state;
    float target[4];
    float normal[4];
    int near = 1;
    int restart = 0;
    int mode;

    if (!func_16BD30(object)) {
        func_16A9E8(object, 10);
        return;
    }
    if (object->step != 0) {
        float dx, dy, dz;
        func_16BC90(object, target);
        dx = target[0] - object->position[0];
        dy = target[1] - object->position[1];
        dz = target[2] - object->position[2];
        if (dx * dx + dy * dy + dz * dz > 0.5f)
            near = 0;
    }

    if (object->step == 0) {
        const float *center;
        mode = func_15FCA0(config->path, state->index);
        func_16BD60(object, 0);
        center = func_0198F0();
        state->height = center[1] + D_002213DC->height * 0.75f;
        if (func_01EBC0(target, normal, object->position, 0x1868, 0, 0.5f)) {
            object->position[0] = target[0];
            object->position[2] = target[2];
            object->position[1] = target[1];
        }
        if (mode == 2)
            object->step = 1;
        else if (mode == 3) {
            func_07A398(object, 2, 0.5f, 0, 1, 0.0f);
            object->step = 5;
        } else {
            func_16AEA0(object, D_001F6A50, 0.13333334f, 0.5f);
        }
    } else if (object->step == 1) {
        func_16BC90(object, target);
        if (0.95f <= func_16B780(object, target, D_001F6A50)) {
            func_07A398(object, 5, 0.125f, 0, 1, 0.0f);
            object->step = 2;
        } else {
            restart = !near;
        }
    } else if (object->step == 2) {
        float time;
        func_16BC90(object, target);
        func_16B780(object, target, D_001F6A50);
        if (func_07A140(object, 0)) {
            if (near) {
                restart = 1;
            } else {
                func_07A398(object, 0, 0.125f, 0, 1, 0.0f);
                object->timer = 0.0f;
                object->step = 4;
            }
        }
        time = func_07A118(object);
        if (0.3f <= time && time <= 0.6333333f && func_014AE8(object, 1.25f, 3.0f, 0.94f)) {
            int variant = func_0270A8();
            float duration = D_00208D00[(D_002096F0 - 1) * 4 + variant + 2].duration;
            func_019A48(2, 2, object->position, object->axis, object, duration, 0.0f);
            object->step = 3;
        }
    } else if (object->step == 3) {
        if (func_07A140(object, 0)) {
            func_07A398(object, 0, 0.125f, 0, 1, 0.0f);
            object->timer = 0.0f;
            object->step = 4;
        }
    } else if (object->step == 4) {
        float interval;
        object->timer += 0.033333335f;
        interval = func_025C08() * 0.5f;
        if (interval <= object->timer)
            object->step = 0;
        else
            restart = !near;
    } else if (object->step == 5) {
        mode = func_15FCA0(config->path, state->index);
        if (mode != 3 && func_07A140(object, 1))
            restart = 1;
    }
    if (restart) {
        object->step = 0;
        func_07A398(object, 3, 0.125f, 0, 1, 0.0f);
    }
}
