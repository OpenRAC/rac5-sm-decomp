/* Effects callback queued with the object as its argument. */
struct EffectGeometry;

struct EffectState {
    float value00;
    float value04;
    char pad08[0x0C];
    float value14;
    unsigned short extent;
};

struct EffectObject {
    char pad00[0x54];
    struct EffectState *state;
};

extern const struct EffectGeometry D_00208DA8;
extern void func_072A00(const struct EffectGeometry *geometry, void *object,
                        unsigned short extent, unsigned short offset,
                        const void *override, float value14, float value00,
                        float value04);

void func_1B2DB8(void *argument)
{
    struct EffectObject *object = argument;
    struct EffectState *state = object->state;

    func_072A00(&D_00208DA8, object, state->extent, 0, 0, state->value14,
                state->value00, state->value04);
}
