/* RAC5 role
 * Symbol: func_1ABE48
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
 * Evidence: The class callback is RatchetShipAnimation::update. func_1AC368,
 *   func_1AC598, func_1AC950, func_1AE6B8 and func_1AE940 are its accepted
 *   phase helpers, func_08B220 tests pad bits, func_083E30 and func_083F98
 *   start and stop voices and g_bRenderPlayerShadow is named by the module.
 *   The meaning of the fields after 0x10C is taken from the voice calls.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1ABE48; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1ABE48 */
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
extern char D_0024F950[];
extern int D_0020D14C;

extern void func_000EF8(int index, void *(*update)(float *scale, float *angle, int system, void *data), char *camera);
extern void *func_001178(float *scale, float *angle, int system, void *data);
extern void func_1AB5D0(void *object);
extern void func_0239C8(void *object, int value);
extern void func_029B50(void);
extern void func_029B58(void);
extern void func_03DAE8(void *object, unsigned int enabled);
extern void func_07FAE8(void *object, int notify);
extern void func_083E30(void *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float volume, float pitch, float near, float far);
extern void func_083F98(void *voice);
extern int func_08B220(int mask);
extern int func_0C1540(void);
extern int func_0C1C10(int a, int b);
extern int func_1AC368(Animation *animation, float step);
extern void func_1AC598(Animation *animation);
extern void func_1AC950(Animation *animation, float step);
extern void func_1ACB68(Animation *animation);
extern int func_1ACDE8(Animation *animation, float step);
extern void func_1AE2F8(Animation *animation, float step);
extern int func_1AE6B8(Animation *animation);
extern void func_1AE940(Animation *animation);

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
        func_083E30(animation, sound, handle, 0, 0, 0, 0, b0, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_1ABE48(Animation *animation, float step)
{
    char *player = D_0024F950;
    Data *data = animation->data;
    Ship *ship = animation->ship;
    int pressed;

    if (data->countdown != 0) {
        if (--data->countdown == 0) {
            g_bRenderPlayerShadow = 0;
            func_0239C8(player, 0);
            func_000EF8(0, func_001178, data->camera);
            data->countdown = 0;
            func_03DAE8(player, 0);
            if (animation->kind == 2)
                func_1AC598(animation);
        }
        return;
    }
    if (ship->node == 0 || !(ship->node->flags & 1)) {
        func_07FAE8(animation, 0);
        return;
    }
    pressed = func_08B220(0x8000);
    data->skip = (pressed & 8) || (data->skip && animation->phase != 0 && animation->phase < 5);
    switch (animation->phase) {
    case 0:
        func_1AC368(animation, step);
        break;
    case 1:
        g_bRenderPlayerShadow = 0;
        if (data->voices[0].handle == 0 && animation->kind == 1)
            Play(animation, data->voices[0].sound, &data->voices[0].handle, 1);
        ship->node->color = 0xFFFFFFFF;
        if (func_1ACDE8(animation, step))
            break;
    case 2:
        g_bRenderPlayerShadow = 0;
        ship->node->color = 0xFF000000;
        func_1AC950(animation, step);
        break;
    case 3:
        g_bRenderPlayerShadow = 0;
        if (animation->kind == 2) {
            if (data->voices[1].handle == 0)
                Play(animation, data->voices[1].sound, &data->voices[1].handle, 0);
        } else {
            func_083F98(data->voices[1].handle);
        }
        if (data->skip)
            animation->time = 1.0f;
        if (animation->kind == 2)
            ship->node->color = Gray(Lerp(0.0f, 255.0f, animation->time), Lerp(255.0f, 255.0f, animation->time));
        else
            ship->node->color = Gray(Lerp(255.0f, 0.0f, animation->time), Lerp(255.0f, 255.0f, animation->time));
        animation->time = 1.0f;
        if (func_1AE6B8(animation)) {
            animation->time = 1.0f;
            if (animation->kind == 2) {
                func_1AE940(animation);
                animation->phase = 4;
            } else if (data->skip) {
                animation->phase = 6;
            } else {
                func_1AC598(animation);
            }
        }
        break;
    case 4:
        g_bRenderPlayerShadow = 0;
        animation->time = 1.0f;
        if (func_1AE6B8(animation)) {
            func_0C1C10(0x10, 0);
            func_029B58();
            animation->phase = 5;
        }
        break;
    case 5:
        func_03DAE8(player, 0);
        if (func_0C1540())
            break;
        if (D_0020D14C == -1 && animation->kind == 2)
            animation->kind = 1;
        switch (animation->kind) {
        case 0:
            animation->phase = 0;
            break;
        case 1:
            func_029B50();
            animation->time = 0.0f;
            func_1AE940(animation);
            animation->phase = 3;
            break;
        case 2:
            func_029B50();
            ship->node->hook->callback = func_1AB5D0;
            Play(animation, data->voices[1].sound, &data->voices[1].handle, 0);
            func_1ACB68(animation);
            break;
        }
        break;
    case 6:
        g_bRenderPlayerShadow = 1;
        func_1AE2F8(animation, step);
        func_083F98(data->voices[0].handle);
        func_083F98(data->voices[1].handle);
        func_083F98(data->voices[2].handle);
        break;
    }
    if (data->skip)
        g_bRenderPlayerShadow = 1;
    data->restart = 0;
}
