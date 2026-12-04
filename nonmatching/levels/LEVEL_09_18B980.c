struct Actor;
struct EffectTemplate;

struct Matrix {
    float axis0[4];
    float axis1[4];
    float axis2[4];
    float position[4];
};

struct EffectMotion {
    float velocity[3];
    char pad0C[4];
    struct Matrix *source;
};

struct Effect {
    char pad00[0x30];
    struct EffectMotion motion;
};

struct EffectState {
    char pad00[0x24];
    unsigned char emit;
    char pad25[3];
    struct Effect *effects[0];
};

struct ActorState {
    char pad00[0x67];
    unsigned char effects_ready;
};

struct Actor {
    char pad00[0x54];
    struct ActorState *state;
    struct EffectState *effect;
};

extern unsigned int D_001E0274;
extern unsigned int D_001F2730;
struct EffectConfig {
    char pad00[0x2C];
    unsigned int count;
};
extern struct EffectConfig D_0020D850;
extern float D_00201A98[3];

extern float func_079A38(struct Actor *actor, struct Matrix *matrix, int point);
extern unsigned int func_18BF08(struct Actor *actor);
extern struct EffectTemplate *func_095BD8(int slot, int index);
extern void func_097070(struct EffectTemplate *preset, const float *position,
                        unsigned int flags, float width, float height, unsigned int color,
                        int duration);
extern int func_0E4EE8(struct Effect **out, const struct EffectConfig *config,
                       struct Matrix *source, int mode, int suppress_callback,
                       int first_flag);
extern void func_0E5028(struct Effect *effect);

static inline void emit(const float *position, unsigned int flags, unsigned int color, int duration)
{
    unsigned int slot;
    unsigned int mask;

    for (slot = 0; slot < 1; slot++) {
        mask = 1 << slot;
        if (D_001E0274 & mask) {
            func_097070(func_095BD8(slot, 0), position, flags, 0.1f, 0.1f,
                        color, duration);
        }
    }
}

void func_18B980(struct Actor *actor)
{
    struct EffectState *effect = actor->effect;
    struct ActorState *state = actor->state;
    struct Matrix matrix;
    float position[3];
    unsigned int color;
    unsigned int count;
    unsigned int i;

    if (!effect->emit) {
        return;
    }

    func_079A38(actor, &matrix, 5);
    position[0] = matrix.position[0] + matrix.axis1[0] * 0.11f;
    position[1] = matrix.position[1] + matrix.axis1[1] * 0.11f;
    position[2] = matrix.position[2] + matrix.axis1[2] * 0.11f;
    color = func_18BF08(actor);
    emit(position, D_001F2730, color, 0);

    func_079A38(actor, &matrix, 4);
    position[0] = matrix.position[0] + matrix.axis1[0] * -0.11f;
    position[1] = matrix.position[1] + matrix.axis1[1] * -0.11f;
    position[2] = matrix.position[2] + matrix.axis1[2] * -0.11f;
    color = func_18BF08(actor);
    emit(position, D_001F2730, color, 0);

    func_079A38(actor, &matrix, 7);
    color = func_18BF08(actor);
    emit(matrix.position, D_001F2730, (color & 0x00ffffffu) | 0xff000000u, 500);

    func_079A38(actor, &matrix, 15);
    if (!state->effects_ready) {
        func_0E4EE8(effect->effects, &D_0020D850, &matrix, 1, 1, 1);
        state->effects_ready = 1;
    }

    count = D_0020D850.count;
    for (i = 0; i < count; i++) {
        struct Effect *entry = effect->effects[i];

        if (entry) {
            struct EffectMotion *motion = &entry->motion;

            motion->source = &matrix;
            motion->velocity[0] = D_00201A98[0] * -0.4f;
            motion->velocity[1] = D_00201A98[1] * -0.4f;
            motion->velocity[2] = D_00201A98[2] * -0.4f;
            func_0E5028(entry);
        }
    }
    effect->emit = 0;
}
