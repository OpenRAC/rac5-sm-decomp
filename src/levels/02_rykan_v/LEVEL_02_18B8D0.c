/* Rykan V callback that emits the configured effect and enters state 8.
 */
typedef struct Actor Actor;
typedef struct EffectGroup EffectGroup;
typedef struct EffectConfig EffectConfig;

typedef struct {
    char pad00[0xDC];
    void (*afterUpdate)(Actor *);
} ActorHook;

struct Actor {
    char pad00[0x48];
    ActorHook *hook;
    char pad4C[0x64 - 0x4C];
    unsigned int flags;
};

extern EffectGroup D_003ADCD8;
extern const EffectConfig D_00238778;

extern void func_1CC360(Actor *actor, EffectGroup *group, const EffectConfig *config);
extern void func_18ACB8(Actor *actor, int state);

void func_18B8D0(Actor *actor)
{
    func_1CC360(actor, &D_003ADCD8, &D_00238778);
    actor->flags &= ~0x40000U;
    func_18ACB8(actor, 8);
    actor->hook->afterUpdate = 0;
}
