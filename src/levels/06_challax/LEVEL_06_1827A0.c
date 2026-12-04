/* Send the object's stored strength and amount to the effect helper. */
typedef struct {
    char pad00[0x04];
    float amount;
    char pad08[0xA8];
    float value;
} EffectState;

typedef struct {
    char pad00[0x54];
    EffectState *effect;
} Object;

extern void func_0ACA68(int owner, unsigned char flag, float value, float amount);

void func_1827A0(Object *object)
{
    EffectState *effect = object->effect;

    func_0ACA68(703, 90, effect->value, effect->amount);
}
