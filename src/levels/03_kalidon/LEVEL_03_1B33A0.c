/* RAC5 role
 * Symbol: func_1B33A0
 * Name: UpdateRatchetShipAnimation
 * Kind: descriptive
 * Subsystem: Ship / Animation
 * Confidence: high
 * Behavior: Update of the ship animation. A start countdown switches the
 *   player off and starts the camera callback, then nothing else runs.
 *   Afterwards it remembers a skip request of the pad, runs the current phase
 *   (approach, intro movement, fade, blend of the camera path, menu, exit) and
 *   writes the next phase, the ship color, the sounds and the player shadow
 *   flag.
 * Evidence: The class callback is RatchetShipAnimation::update. func_1B38C0,
 *   func_1B3AF0, func_1B3EA8, func_1B5C10 and func_1B5E98 are its accepted
 *   phase helpers, func_087DE0 tests pad bits, func_0807B0 and func_080918
 *   start and stop voices and g_bRenderPlayerShadow is named by the module.
 *   The meaning of the fields after 0x10C is taken from the voice calls.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1B33A0; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1B33A0 */
typedef struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct Hook {
    char pad00[0xDC];
    void (*callback)(void *object);
} Hook;

typedef struct Node {
    char pad00[0x48];
    Hook *hook;
    char pad4C[0x18];
    int flags;
    char pad68[4];
    unsigned int color;
} Node;

typedef struct Ship {
    char pad00[0x10];
    Node *node;
} Ship;

typedef struct Voice {
    void *handle;
    Sound *sound;
} Voice;

typedef struct Data {
    char pad000[0x78];
    char camera[0x90];
    unsigned char countdown;
    unsigned char skip;
    unsigned char restart;
    char pad10B;
    Voice voices[3];
} Data;

typedef struct Animation {
    char pad00[0x45];
    unsigned char kind;
    unsigned char phase;
    char pad47[0xD];
    Ship *ship;
    Data *data;
    char pad5C[0x14];
    float time;
} Animation;

extern unsigned char g_bRenderPlayerShadow;
extern char D_0024FFC0[];
extern int D_0020C64C;

extern void func_0010F0(int index, void *(*update)(float *scale, float *angle, int system, void *data), char *camera);
extern void *func_001398(float *scale, float *angle, int system, void *data);
extern void func_1B2B28(void *object);
extern void func_023AB0(void *object, int value);
extern void func_029EA0(void);
extern void func_029EA8(void);
extern void func_03A388(void *object, unsigned int enabled);
extern void func_07C468(void *object, int notify);
extern void func_0807B0(void *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float volume, float pitch, float near, float far);
extern void func_080918(void *voice);
extern int func_087DE0(int mask);
extern int func_0BBB18(void);
extern int func_0BC1E8(int a, int b);
extern int func_1B38C0(Animation *animation, float step);
extern void func_1B3AF0(Animation *animation);
extern void func_1B3EA8(Animation *animation, float step);
extern void func_1B40C0(Animation *animation);
extern int func_1B4340(Animation *animation, float step);
extern void func_1B5850(Animation *animation, float step);
extern int func_1B5C10(Animation *animation);
extern void func_1B5E98(Animation *animation);

static inline float Lerp(float a, float b, float t)
{
    return (1.0f - t) * a + t * b;
}

static inline unsigned int Gray(int level, int alpha)
{
    return (alpha << 24) | (level << 16) | (level << 8) | level;
}

static inline void Play(Animation *animation, Sound *sound, void **handle, int b0)
{
    if (sound != 0)
        func_0807B0(animation, sound, handle, 0, 0, 0, 0, b0, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_1B33A0(Animation *animation, float step)
{
    char *player = D_0024FFC0;
    Data *data = animation->data;
    Ship *ship = animation->ship;
    int pressed;

    if (data->countdown != 0) {
        if (--data->countdown == 0) {
            g_bRenderPlayerShadow = 0;
            func_023AB0(player, 0);
            func_0010F0(0, func_001398, data->camera);
            data->countdown = 0;
            func_03A388(player, 0);
            if (animation->kind == 2)
                func_1B3AF0(animation);
        }
        return;
    }
    if (ship->node == 0 || !(ship->node->flags & 1)) {
        func_07C468(animation, 0);
        return;
    }
    pressed = func_087DE0(0x8000);
    data->skip = (pressed & 8) || (data->skip && animation->phase != 0 && animation->phase < 5);
    switch (animation->phase) {
    case 0:
        func_1B38C0(animation, step);
        break;
    case 1:
        g_bRenderPlayerShadow = 0;
        if (data->voices[0].handle == 0 && animation->kind == 1)
            Play(animation, data->voices[0].sound, &data->voices[0].handle, 1);
        ship->node->color = 0xFFFFFFFF;
        if (func_1B4340(animation, step))
            break;
    case 2:
        g_bRenderPlayerShadow = 0;
        ship->node->color = 0xFF000000;
        func_1B3EA8(animation, step);
        break;
    case 3:
        g_bRenderPlayerShadow = 0;
        if (animation->kind == 2) {
            if (data->voices[1].handle == 0)
                Play(animation, data->voices[1].sound, &data->voices[1].handle, 0);
        } else {
            func_080918(data->voices[1].handle);
        }
        if (data->skip)
            animation->time = 1.0f;
        if (animation->kind == 2)
            ship->node->color = Gray(Lerp(0.0f, 255.0f, animation->time), Lerp(255.0f, 255.0f, animation->time));
        else
            ship->node->color = Gray(Lerp(255.0f, 0.0f, animation->time), Lerp(255.0f, 255.0f, animation->time));
        animation->time = 1.0f;
        if (func_1B5C10(animation)) {
            animation->time = 1.0f;
            if (animation->kind == 2) {
                func_1B5E98(animation);
                animation->phase = 4;
            } else if (data->skip) {
                animation->phase = 6;
            } else {
                func_1B3AF0(animation);
            }
        }
        break;
    case 4:
        g_bRenderPlayerShadow = 0;
        animation->time = 1.0f;
        if (func_1B5C10(animation)) {
            func_0BC1E8(0x10, 0);
            func_029EA8();
            animation->phase = 5;
        }
        break;
    case 5:
        func_03A388(player, 0);
        if (func_0BBB18())
            break;
        if (D_0020C64C == -1 && animation->kind == 2)
            animation->kind = 1;
        switch (animation->kind) {
        case 0:
            animation->phase = 0;
            break;
        case 1:
            func_029EA0();
            animation->time = 0.0f;
            func_1B5E98(animation);
            animation->phase = 3;
            break;
        case 2:
            func_029EA0();
            ship->node->hook->callback = func_1B2B28;
            Play(animation, data->voices[1].sound, &data->voices[1].handle, 0);
            func_1B40C0(animation);
            break;
        }
        break;
    case 6:
        g_bRenderPlayerShadow = 1;
        func_1B5850(animation, step);
        func_080918(data->voices[0].handle);
        func_080918(data->voices[1].handle);
        func_080918(data->voices[2].handle);
        break;
    }
    if (data->skip)
        g_bRenderPlayerShadow = 1;
    data->restart = 0;
}
