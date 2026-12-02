/*
 * USA Level 01: 756 bytes for a 748-byte body with the default GCC profile.
 * The first differing word is at +0x04. Retry with the division guard
 * setting measured for other level bodies and review the event exit order.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vector;

typedef struct {
    Vector direction;
    float extra;
} Motion;

typedef struct {
    unsigned char pad_00[0x18];
    unsigned char flags;
    unsigned char pad_19[3];
} Slot;

typedef struct {
    unsigned char pad_00[0x58];
    Slot *slots;
} Controller;

typedef struct {
    unsigned char pad_00[0x30];
    Controller *controller;
} Link;

typedef struct {
    unsigned char pad_00[0x10];
    unsigned short handle;
    unsigned char pad_12;
    unsigned char pool;
    unsigned char pad_14[0x20];
    Motion motion;
    unsigned char pad_44[0x2c];
    float elapsed;
    unsigned char pad_74[8];
    int motion_timer;
    unsigned char pad_80[4];
    unsigned char slot;
    unsigned char pad_85[7];
    unsigned char initial_mode;
} State;

typedef struct {
    unsigned char pad_00[0x45];
    unsigned char mode;
    unsigned char pad_46[0xe];
    Link *link;
    State *state;
    unsigned char pad_5c[8];
    unsigned int flags;
} Object;

typedef struct {
    unsigned char data[0x68];
} EffectPool;

typedef struct {
    float fields[4];
} TimingEntry;

extern TimingEntry D_00219E00[][4];
extern int D_0021A7F0;
extern EffectPool D_0022F6F8[];
extern float D_00229540[];
extern float D_00229550[];
extern int func_028290(void);
extern void func_0170C0(Object *, int, Controller *, unsigned char);
extern void func_07C670(Object *, int);
extern void func_095858(EffectPool *, unsigned int);
extern void func_1C1E90(Object *, int, int);
extern void func_0146C0(Motion *, Object *, const Vector *, const Motion *, Object *);
extern void func_1CDBC8(Motion *, Object *, const Vector *, const Motion *, Object *, float, float);
extern int rand(void);

int func_1C1950(Object *object, int event, int index, const Vector *point,
                const Motion *motion, Object *other, float step)
{
    Link *link = object->link;
    State *state = object->state;
    Controller *controller;
    float limit;
    int timing;

    if (object->mode >= 13 && event != 7)
        return 1;

    timing = func_028290();
    limit = D_00219E00[D_0021A7F0 - 1][timing].fields[1];

    if (event == 6 && state->elapsed < limit) {
        func_0170C0(object, 1, link->controller, state->slot);
    } else if (event == 7) {
        func_0170C0(object, 0, link->controller, state->slot);
    } else if (event == 10) {
        goto destroy;
    }

    controller = link->controller;
    if (controller != 0)
        controller->slots[state->slot].flags &= ~4;

    state->elapsed += step;
    if (limit <= state->elapsed) {
        func_0170C0(object, 0, link->controller, state->slot);
        if (event == 11)
            goto destroy;
        object->flags |= 8;
        if (state->handle != 0xffff) {
            func_095858(&D_0022F6F8[state->pool], state->handle);
            state->handle = 0xffff;
        }
        if (rand() % 3 == 0) {
            func_1C1E90(object, object->mode, 13);
        } else {
            func_1CDBC8(&state->motion, object, point, motion, other,
                         D_00229540[index], D_00229550[index]);
            func_1C1E90(object, object->mode, 14);
        }
        return 3;
    }

    if (index != 0) {
        if (state->motion_timer == 0) {
            state->motion_timer = 15;
            state->initial_mode = object->mode < 3;
            func_0146C0(&state->motion, object, point, motion, other);
            state->motion.extra = 0.0f;
            func_1C1E90(object, 0xff, 10);
        } else if (object->mode == 10) {
            func_0146C0(&state->motion, object, point, motion, other);
            state->motion.extra = 0.0f;
        }
    }
    return 2;

destroy:
    func_07C670(object, 1);
    return 3;
}
