/* RAC5 role
 * Symbol: func_13FFD8
 * Name: SeedEffectAngle
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Sets the initial value to 1.6666999, saves the signed mode and chooses a
 *   random angle over one turn.
 * Evidence: func_13D688 supplies the effect record. The random fraction is multiplied
 *   by two pi. The first value's units are unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1412B0
 */
typedef struct {
    float f00;
    char pad[0x18];
    float f1C;
    int f20;
} Rec;

extern int rand(void);

void func_13FFD8(char *a0, Rec *a1, signed char a2)
{
    float k = 6.2831855f;
    int r;

    a1->f00 = 1.6666999f;
    r = rand();
    a1->f20 = a2;
    a1->f1C = (float)r * 4.656612873077393e-10f * k;
}
