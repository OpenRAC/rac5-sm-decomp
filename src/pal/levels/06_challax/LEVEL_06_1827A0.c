/* RAC5 role
 * Symbol: func_1827A0
 * Name: StartTurretEffect
 * Kind: descriptive
 * Subsystem: Actors / Turrets
 * Confidence: medium
 * Behavior: Submits the medic turret's values for entry 5872 with parameter 75.
 * Evidence: Lvl06MedicTurret_Update calls this routine. func_0ACA68 resets the effect
 *   state and clamps the amount to at least zero. The effect's appearance is unknown.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x183C58
 */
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

    func_0ACA68(5872, 75, effect->value, effect->amount);
}
