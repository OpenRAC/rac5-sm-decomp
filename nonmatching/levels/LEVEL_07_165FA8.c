/* Dreamtime joint samples for the actor's paired particle effects.
 *
 * Pinned link measurement pending.
 * Keeps the signed selector exclusions and reloads both emitter handles
 * after calls. Reopen with a pinned comparison of the vector temporaries and
 * mixed argument banks.
 */
typedef struct {
    unsigned char reserved_00[0xcc];
    float attachment[3];
    unsigned char reserved_d8[0x3a];
    signed char attachment_selector;
} DreamtimeEffectState;

typedef struct {
    unsigned char reserved_00[0x20];
    float direction[3];
    unsigned char reserved_2c[0x2c];
    DreamtimeEffectState *effect;
    unsigned char reserved_5c[8];
    unsigned int flags;
} DreamtimeEffectActor;

typedef struct DreamtimeEffectPreset DreamtimeEffectPreset;

extern int D_00234AC8[];
extern DreamtimeEffectPreset D_0021B940;
extern DreamtimeEffectPreset D_0021B988;
extern int D_0021B980;
extern int D_0021B9C8;
extern void func_07F200(void *actor, float *position, int joint);
extern void func_1F6DC0(int handle, DreamtimeEffectPreset *preset,
                        float *position, float *direction, int count,
                        float spread, float scale);

void func_165FA8(DreamtimeEffectActor *actor)
{
    DreamtimeEffectState *effect = actor->effect;
    int selector = effect->attachment_selector;
    float position[3];
    float direction[3];

    if (selector != -1 && selector != 1)
        func_07F200(actor, effect->attachment, D_00234AC8[selector]);

    if (actor->flags & 0x20)
        return;

    func_07F200(actor, position, 13);
    direction[0] = -actor->direction[0];
    direction[1] = -actor->direction[1];
    direction[2] = -actor->direction[2];
    direction[0] *= 0.16666667f;
    direction[1] *= 0.16666667f;
    direction[2] *= 0.16666667f;

    func_1F6DC0(D_0021B980, &D_0021B940, position, direction, 4, 0.0f, 0.0f);
    func_1F6DC0(D_0021B9C8, &D_0021B988, position, direction, 2, 0.0f, 0.0f);

    func_07F200(actor, position, 11);
    func_1F6DC0(D_0021B980, &D_0021B940, position, direction, 4, 0.0f, 0.0f);
    func_1F6DC0(D_0021B9C8, &D_0021B988, position, direction, 2, 0.0f, 0.0f);
}
