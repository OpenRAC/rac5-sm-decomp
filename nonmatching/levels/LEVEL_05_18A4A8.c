/* USA LEVEL_05 0x18A4A8, pinned / gnu-ee-trial, -O2 -G0.
 * 1300/1252 linked bytes, 316 differing words starting at +0x04.
 * Resolve the transition helper contracts and recover original vector-copy lifetimes. */

typedef struct {
    unsigned char pad_00[0x10];
    float from[4];
    float direction[4];
    float to[4];
} Destination;

typedef struct {
    Destination *destination;
    void *delayed_target;
    unsigned char immediate;
} Config;

typedef struct {
    unsigned char storage[0x20];
} Emitter;

typedef struct {
    Emitter emitters[3];
    int sample;
    unsigned char index;
} State;

typedef struct {
    unsigned char pad_00[0x20];
    float axis[4];
    float position[4];
    unsigned char pad_40[5];
    unsigned char busy;
    unsigned char step;
    unsigned char pad_47[0xD];
    Config *config;
    State *state;
    unsigned char pad_5C[0x14];
    float timer;
} Object;

typedef struct {
    unsigned char pad_00[0x30];
    float position[4];
    unsigned char pad_40[0x1C0];
    float old_direction[4];
    float direction[4];
    unsigned char pad_220[0xBC];
    float target_height;
    float height;
} Player;

extern Player D_00220E40;
extern unsigned int D_001F7888;
extern unsigned int D_001F7850;
extern unsigned int g_RENDEREFFECT_COLORMUL_Color;
extern float g_RENDEREFFECT_SWIRLY_InnerRadius;

extern int func_016670(void *, int *, char *, float);
extern void func_085740(unsigned int);
extern void func_162870(void *, unsigned int);
extern unsigned int func_11CC58(unsigned int, unsigned int, float);
extern float func_17DF10(void);
extern void func_019E40(int, int);
extern void func_0038B8(float *, int, int, float);
extern void func_039D00(int);
extern void func_17DEF0(void);
extern void func_106F00(Emitter *, int);
extern int rand(void);

static __inline__ float SquareDistance(const float *first, const float *second)
{
    float x = first[0] - second[0];
    float y = first[1] - second[1];
    float z = first[2] - second[2];
    return x * x + y * y + z * z;
}

static __inline__ void AdvanceTimer(Object *object)
{
    object->timer += 0.033333335f;
    if (1.0f < object->timer)
        object->timer = 1.0f;
}

void func_18A4A8(Object *object)
{
    Config *config = object->config;
    State *state = object->state;
    float *position = D_00220E40.position;
    float point[3];
    float radius;
    unsigned int color;
    int high;
    int low;
    int i;

    func_016670(object->position, &state->sample, 0, 3.0f);
    if (!object->busy) {
        if (900.0f <= SquareDistance(position, object->position))
            return;
        point[0] = object->position[0] + object->axis[0] * -0.5f;
        point[1] = object->position[1] + object->axis[1] * -0.5f;
        point[1] -= 0.5f;
        point[2] = object->position[2] + object->axis[2] * -0.5f;
        if (SquareDistance(position, point) <= 1.5f) {
            if (config->immediate) {
                func_019E40(23, 1);
                return;
            }
            func_085740(0);
            object->timer = 0.0f;
            object->busy = 1;
            object->step = 0;
        } else if (config->delayed_target) {
            object->timer += 0.033333335f;
            if (5.0f <= object->timer) {
                func_162870(config->delayed_target, state->index);
                return;
            }
        }
    } else if (object->step == 0) {
        AdvanceTimer(object);
        g_RENDEREFFECT_COLORMUL_Color = func_11CC58(0xFFFFFFFFu, 0xFFFF0000u, object->timer);
        radius = func_17DF10();
        g_RENDEREFFECT_SWIRLY_InnerRadius = (-64.0f - radius) * object->timer + radius;
        if (object->timer == 1.0f) {
            Destination *destination = config->destination;
            if (!destination) {
                func_019E40(6, 1);
                return;
            }
            D_00220E40.target_height = destination->to[1];
            D_00220E40.height = destination->to[1];
            for (i = 0; i < 3; i++)
                destination->from[i] = position[i];
            for (i = 0; i < 3; i++)
                D_00220E40.direction[i] = destination->direction[i];
            for (i = 0; i < 3; i++)
                D_00220E40.old_direction[i] = destination->direction[i];
            object->step = 1;
            object->timer = 0.0f;
        }
    } else if (object->step == 1) {
        Destination *destination;
        float time;
        func_0038B8(config->destination->direction, 100, 3, 0.1f);
        func_039D00(0);
        func_17DEF0();
        AdvanceTimer(object);
        destination = config->destination;
        time = object->timer;
        for (i = 0; i < 3; i++)
            position[i] = (destination->to[i] - destination->from[i]) * time + destination->from[i];
        g_RENDEREFFECT_COLORMUL_Color = func_11CC58(0xFFFF0000u, 0xFFFFFFFFu, object->timer);
        radius = func_17DF10();
        g_RENDEREFFECT_SWIRLY_InnerRadius = (radius - -64.0f) * object->timer + -64.0f;
        if (object->timer == 1.0f) {
            func_085740(2);
            object->timer = 0.0f;
            object->busy = 0;
        }
    }

    if ((rand() >> 30) != 0) {
        high = 64 + rand() % 5;
        low = rand() % 64;
    } else {
        high = rand() % 69;
        low = 0;
    }
    color = 0xFF000000u | (unsigned int)high << 16 | (unsigned int)low;
    if (config->immediate) {
        D_001F7888 = 0xFFFFFFFFu;
        D_001F7850 = color;
    } else {
        D_001F7888 = color;
    }
    func_106F00(&state->emitters[0], 1);
    func_106F00(&state->emitters[1], 8);
    if (rand() % 30 < 2)
        func_106F00(&state->emitters[2], 1);
}
