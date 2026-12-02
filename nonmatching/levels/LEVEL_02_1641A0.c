/* LEVEL_02:0x1641A0, 764 retail bytes. Update phase effects and deliver a
 * gated nearby-object event. Resume with a pinned link to compare the
 * matrix and effect-record stack layout and the typed indirect call. */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Actor Actor;
typedef void (*Event)(Actor *, int, int, const float *, float, int, Actor *);

typedef struct ActorClass {
    unsigned char reserved_00[0x20];
    Event event;
    unsigned int id;
} ActorClass;

typedef struct Link {
    unsigned char reserved_00[0x0c];
    unsigned short flags;
} Link;

typedef struct Runtime {
    unsigned char reserved_00[0x48];
    Link link;
    unsigned char reserved_56[0x1e];
    unsigned char event_delivered;
} Runtime;

typedef union ActorState {
    unsigned int word;
    struct {
        unsigned char slot, state, phase, reserved_03;
    } bytes;
} ActorState;

struct Actor {
    Vec4 basis[3];
    float position[4];
    ActorClass *class;
    ActorState state;
    unsigned char reserved_48[0x10];
    Runtime *runtime;
    unsigned char reserved_5c[8];
    unsigned int flags;
};

typedef struct EffectParams {
    Vec4 *basis;
    float angle;
    const void *preset;
} EffectParams;

typedef struct EffectOutput {
    unsigned int mode;
    unsigned int flags;
} EffectOutput;

extern const unsigned char D_003AAF38[];
extern unsigned int D_0021C4C4;
extern unsigned int D_0022F770;
extern const float D_0022EDA0[][4][4];

extern float func_083378(void *actor);
extern void func_083968(void *actor, float *position, int joint);
extern char *func_01ACB0(void);
extern void func_164AB0(Actor *actor, float *position, char *preset);
extern void func_0E7F48(float start, float end, EffectOutput *out,
                        EffectParams *params, int count);
extern unsigned int func_01CD48(Actor **out, int capacity, const float *position,
                                 int kind, int mask, int filter, int enabled,
                                 float radius);
extern int func_028A78(void);

static __inline__ void emit_phase_effect(Actor *actor)
{
    float position[4];
    Vec4 basis[3];
    EffectParams params;
    EffectOutput out;

    func_083968(actor, position, 10);
    position[3] = 1.0f;
    func_164AB0(actor, position, func_01ACB0());
    actor->state.bytes.phase = 1;

    basis[0] = actor->basis[0];
    basis[1] = actor->basis[2];
    basis[2] = actor->basis[1];
    params.basis = basis;
    params.angle = 0.785398185f;
    params.preset = D_003AAF38;
    out.mode = D_0021C4C4;
    out.flags = 0;
    func_0E7F48(0.0f, 0.0f, &out, &params, 100);
}

void func_1641A0(Actor *actor)
{
    Runtime *runtime = actor->runtime;
    float position[4];
    Actor *nearby[32];
    unsigned int count;
    unsigned int i;
    float time;

    actor->flags &= ~0x40000u;
    time = func_083378(actor);
    if ((actor->state.word & 0x00ffff00u) == 0x600 &&
        0.333333343f <= time) {
        emit_phase_effect(actor);
    }

    if (actor->state.bytes.state != 8 ||
        !(0.166666672f <= time && time <= 0.433333337f)) {
        return;
    }

    func_083968(actor, position, 10);
    runtime->link.flags |= 8;
    count = func_01CD48(nearby, 32, position, 0x129, 0x101, 0xffff, 1, 0.75f);
    runtime->link.flags &= ~8;

    for (i = 0; i < count; i++) {
        Actor *target = nearby[i];
        ActorClass *class = target->class;

        if (class->event &&
            (class->id != 0xc7358c6bu || !runtime->event_delivered)) {
            unsigned int mode = func_028A78();
            float amount = D_0022EDA0[D_0022F770 - 1][mode][2];

            class->event(target, 2, 2, actor->position, amount, 0, actor);
            runtime->event_delivered = 1;
        }
    }
}
