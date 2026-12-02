/* Run the one-shot effect hook, preserving its state and render-slot tests.
 *
 * USA Rykan V reproduces all 268 bytes with the pinned GCC -O2 -G0 route.
 * The getter returns a pointer to the selected render context.
 * The original boolean selector occupies a full argument word.
 */
typedef struct HookMotion {
    unsigned char reserved_00[0xc2];
    unsigned char effect_started;
    unsigned char reserved_c3[3];
    unsigned char skip_setup;
} HookMotion;

typedef struct Obj {
    unsigned char reserved_00[0x45];
    unsigned char state;
    unsigned char reserved_46[0x0e];
    HookMotion *motion;
} Obj;

typedef struct RenderContext RenderContext;

extern unsigned int D_0020B434;
extern unsigned int D_0021C44C;

extern void func_035C68(Obj *actor);
extern void func_083968(void *actor, float *position, int joint);
extern RenderContext *func_09F9F8(unsigned int slot, int alternate);
extern void func_0A0E90(RenderContext *context, const float *position,
                        unsigned int effect_flags, float width, float height,
                        unsigned int color, int depth_offset);
extern void func_036608(Obj *actor);

static __inline__ void emit_at_point(float *position, unsigned int effect_flags)
{
    unsigned int slot;

    for (slot = 0; slot < 1; slot++) {
        unsigned int mask = 1U << slot;
        if (D_0020B434 & mask) {
            func_0A0E90(func_09F9F8(slot, 0), position,
                        effect_flags, 0.1f, 0.1f, 0xaa0000ffu, 0);
        }
    }
}

void func_15F9B0(Obj *actor)
{
    HookMotion *motion = actor->motion;
    float position[3];

    if (motion->effect_started) {
        return;
    }
    motion->effect_started = 1;
    if (actor->state == 0 || actor->state == 6) {
        return;
    }

    if (!motion->skip_setup) {
        func_035C68(actor);
    }
    func_083968(actor, position, 10);
    emit_at_point(position, D_0021C44C);
    func_036608(actor);
}
