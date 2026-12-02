/* USA LEVEL_08.REL 0x1784E0.
 * Profile pinned linked 964/908 bytes.
 * 228 differing words, starting at +0x2C.
 * Next trial. Reconcile the order of mode checks and the duplicated per-channel
 * conversion. Use the accepted mode callers to preserve the color state and
 * notification order.
 */

typedef struct Actor Actor;

typedef struct {
    char pad0[0x0C];
    unsigned char color_a[3];
    char pad0F[9];
    unsigned char color_b[3];
} ColorSettings;

typedef struct {
    char pad0[0x54];
    ColorSettings *settings;
} ColorActor;

typedef struct {
    char pad0[4];
    ColorActor *color_actor;
    void *mode_zero_target;
    void *mode_one_target;
    unsigned char color[3];
} Settings;

typedef struct {
    char pad0[0x0C];
    Actor *actors;
    char pad10[0x20];
    int count;
} ActorGroup;

typedef struct {
    int saved_color;
    ActorGroup *group_two;
    ActorGroup *group_three_a;
    ActorGroup *group_three_b;
    float blend;
    char pad14[3];
    unsigned char color[3];
    unsigned char notify;
} State;

struct Actor {
    char pad0[0x45];
    unsigned char mode;
    unsigned char step;
    char pad47[0x0D];
    Settings *settings;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
    char pad74[0x0C];
};

extern int D_0026A594, D_0026A5A4;
extern int g_RENDEREFFECT_COLORMUL_Color;
extern void func_017BB0(unsigned int, unsigned int);
extern void func_017B90(unsigned int, unsigned int);
extern void func_1AD3F0(void *);
extern void func_199740(Actor *);
extern void func_1C0BB0(Actor *);
extern void func_1E7F20(Actor *);

static inline void set_channel(ColorSettings *color, int channel, unsigned char value)
{
    color->color_b[channel] = value;
    color->color_a[channel] = value;
}

void func_1784E0(Actor *actor, int mode)
{
    Settings *settings = actor->settings;
    State *state = actor->state;
    ColorSettings *output;
    Settings *color_settings;
    State *color_state;
    unsigned char *base, *target;
    Actor *first, *end;

    if (mode == 1) {
        float blend;

        actor->timer = 1800.0f;
        state->blend = 0.0f;
        color_settings = actor->settings;
        color_state = actor->state;
        blend = state->blend;
        output = color_settings->color_actor->settings;
        base = color_settings->color;
        target = color_state->color;
        set_channel(output, 0, (int)((target[0] - base[0]) * blend + base[0]));
        set_channel(output, 1, (int)((target[1] - base[1]) * blend + base[1]));
        set_channel(output, 2, (int)((target[2] - base[2]) * blend + base[2]));
        func_017BB0(1, 0x00FFFFFF);
        func_017B90(0, 2);
        g_RENDEREFFECT_COLORMUL_Color = D_0026A594;
        if (state->notify) {
            func_1AD3F0(settings->mode_one_target);
        }
    } else if (mode == 0) {
        actor->timer = 1800.0f;
        state->blend = 1.0f;
        color_settings = actor->settings;
        color_state = actor->state;
        output = color_settings->color_actor->settings;
        base = color_settings->color;
        target = color_state->color;
        set_channel(output, 0, (int)(float)(target[0] - base[0]) + base[0]);
        set_channel(output, 1, (int)(float)(target[1] - base[1]) + base[1]);
        set_channel(output, 2, (int)(float)(target[2] - base[2]) + base[2]);
        func_017BB0(1, 0xFFFFFFFF);
        g_RENDEREFFECT_COLORMUL_Color = D_0026A5A4;
        if (state->notify) {
            func_1AD3F0(settings->mode_zero_target);
        }
    } else if (mode == 2) {
        state->saved_color = g_RENDEREFFECT_COLORMUL_Color;
        actor->timer = 1.0f;
        actor->step = 0;
        first = state->group_two->actors;
        end = first + state->group_two->count;
        for (; first != end; ++first) {
            if (first->flags & 1) {
                func_199740(first);
            }
        }
    } else if (mode == 3) {
        state->saved_color = g_RENDEREFFECT_COLORMUL_Color;
        func_017B90(2, 2);
        actor->step = 0;
        actor->timer = 1.0f;
        first = state->group_three_a->actors;
        end = first + state->group_three_a->count;
        for (; first != end; ++first) {
            if (first->flags & 1) {
                func_1C0BB0(first);
            }
        }
        first = state->group_three_b->actors;
        end = first + state->group_three_b->count;
        for (; first != end; ++first) {
            if (first->flags & 1) {
                func_1E7F20(first);
            }
        }
    }
    actor->mode = mode;
}
