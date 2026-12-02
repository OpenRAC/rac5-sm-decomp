typedef struct Actor Actor;
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char pad_00[0x18];
    unsigned char flags;
    unsigned char pad_19[3];
} Slot;

typedef struct {
    unsigned char pad_00[0x58];
    Slot *slots;
} SlotOwner;

typedef struct {
    unsigned char pad_00[4];
    Vec4 *position;
} PositionSource;

typedef struct {
    float x, z;
    float motion_x, motion_z;
    void *probe;
    unsigned char pad_14[8];
    float speed;
    float target_x, target_z;
    unsigned char pad_28[8];
    SlotOwner *owner;
    unsigned char pad_34[4];
    void *reference;
    unsigned char pad_3C;
    unsigned char active;
    unsigned char pad_3E[2];
    PositionSource *source;
} Steering;

typedef struct {
    unsigned short handle;
    unsigned char pad_02;
    unsigned char pool_index;
    unsigned char pad_04[0x40];
    float rate;
    int timer;
    unsigned char slot_index;
    unsigned char slot_result;
} State;

typedef struct {
    unsigned char pad_00[8];
    float multiplier;
} Parameters;

typedef struct {
    unsigned char animation;
    unsigned char pad_01[2];
    unsigned char blend_percent;
} BlendPreset;

struct Actor {
    unsigned char pad_00[0x45];
    unsigned char mode;
    unsigned char submode;
    unsigned char pad_47;
    Parameters *parameters;
    unsigned char pad_4C[8];
    Steering *steering;
    State *state;
    unsigned char pad_5C[8];
    unsigned int flags;
    unsigned char pad_68[8];
    float timer;
};

extern const BlendPreset D_00271738;
extern char D_0027E978[][0x68];
extern int rand(void);
extern float func_084B98(Actor *actor, unsigned int animation);
extern void func_0314D0(Steering *steering, Actor *actor, void *reference,
                         unsigned char *slot);
extern void func_084C98(Actor *actor, unsigned int animation, float blend,
                         int flags, int repeat, float rate);
extern void func_08CF40(void *probe, Vec4 *position);
extern int func_084DB0(Actor *actor);
extern float func_0849E8(Actor *actor);
extern void func_09D778(char *pool, unsigned int handle);
extern void func_21D820(int argument, float scale);
extern void func_07B030(Actor *actor);

void func_1C1258(Actor *actor, int old_mode, int mode)
{
    Steering *steering = actor->steering;
    State *state = actor->state;
    unsigned int animation;

    if (old_mode == 1)
        steering->owner->slots[state->slot_index].flags &= (unsigned char)~4;

    switch (mode) {
    case 0:
        func_084B98(actor, 10);
        actor->timer = (float)(rand() % 30 + 60);
        mode = 3;
        break;
    case 1:
        func_0314D0(steering, actor, steering->reference, &state->slot_result);
        func_084B98(actor, 3);
        break;
    case 3:
        steering->speed = 0.0f;
        steering->target_z = 0.0f;
        steering->target_x = 0.0f;
        steering->motion_x = 0.0f;
        steering->motion_z = 0.0f;
        func_084C98(actor, 10, 0.15f, 0, 1, steering->speed);
        actor->timer = (float)(rand() % 30 + 60);
        break;
    case 4:
        animation = 11;
        goto select_animation;
    case 5: {
        Vec4 position;
        func_084C98(actor, 16, 0.15f, 0, 1, 0.0f);
        func_08CF40(steering->probe, &position);
        steering->x = position.x;
        steering->z = position.z;
        actor->timer = (float)(rand() % 30 + 60);
        break;
    }
    case 6:
        if (func_084DB0(actor) != 16)
            func_084C98(actor, 16, 0.15f, 0, 1, 0.0f);
        actor->timer = (float)(rand() % 30 + 30);
        break;
    case 7:
        animation = 0;
        goto select_animation;
    case 8:
        animation = 2;
        goto select_animation;
    case 9:
        actor->timer = 150.0f;
        steering->speed = 0.0f;
        steering->target_z = 0.0f;
        steering->target_x = 0.0f;
        steering->motion_x = 0.0f;
        steering->motion_z = 0.0f;
        func_084C98(actor, 3, 0.15f, 0, 1, steering->speed);
        break;
    case 10:
        func_084C98(actor, 4, 0.15f, 0, 1, 0.0f);
        state->rate = steering->speed / (float)(int)(func_0849E8(actor) * 30.0f);
        break;
    case 11:
        animation = 9;
        goto select_animation;
    case 12:
        animation = 13;
        goto select_animation;
    case 13:
        animation = 12;
        goto select_animation;
    case 14:
        animation = 14;
        goto select_animation;
    case 15:
        animation = 1;
        goto select_animation;
    case 16:
        func_084C98(actor, 15, 0.15f, 0, 1, 0.0f);
        actor->parameters->multiplier = (float)rand() * 4.656613e-10f * 0.40000004f + 0.8f;
        break;
    case 17: {
        Vec4 *position;
        if (func_084DB0(actor) != 3)
            func_084C98(actor, 3, 0.15f, 0, 1, 0.0f);
        position = steering->source->position;
        steering->x = position->x;
        steering->z = position->z;
        break;
    }
    case 18:
        animation = 10;
        goto select_animation;
    case 19:
        state->timer = 90;
        animation = 5;
        goto select_animation;
    case 20: {
        BlendPreset preset;
        if (state->handle != 0xFFFF) {
            func_09D778(D_0027E978[state->pool_index], state->handle);
            state->handle = 0xFFFF;
        }
        preset = D_00271738;
        actor->submode = 0;
        actor->flags |= 8;
        func_084C98(actor, preset.animation, preset.blend_percent * 0.01f,
                    0, 1, 0.0f);
        break;
    }
    case 21:
        if (steering->active == 0)
            func_21D820((int)actor, 0.6f);
        func_07B030(actor);
        break;
    default:
        break;
    }
    actor->mode = (unsigned char)mode;
    return;

select_animation:
    func_084C98(actor, animation, 0.15f, 0, 1, 0.0f);
    actor->mode = (unsigned char)mode;
}

/*
 * USA LEVEL_08.REL 0x1C1258 to 0x1C17AC exclusive.
 * Pinned GNU EE trial, -O2 -G0, with the SN linker.
 * 1204 of 1364 code bytes, 317 differing words, first at +0x8.
 * Packed switch table has 21 differing words, first at +0x0.
 * Compare the first rand and constant remainder scheduling before revisiting the case layout.
 */
