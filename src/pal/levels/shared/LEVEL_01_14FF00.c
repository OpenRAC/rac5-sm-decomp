/* RAC5 role
 * Symbol: func_14FF00
 * Name: InitEffectColor
 * Kind: inferred
 * Subsystem: Effects / Particles
 * Confidence: low
 * Behavior: Sets a packed color to 0xFF7FCCFF, sets the next parameter to 14.4 and clears
 *   the last field.
 * Evidence: The shared initializer writes three consecutive fields without consulting an
 *   owner. The color interpretation and the units of the float are uncertain.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x135EB8
 */
typedef struct {
    int f_00;
    float f_04;
    int f_08;
} Rec;

void func_14FF00(Rec *p)
{
    p->f_00 = (int)0xFF7FCCFF;
    p->f_04 = 14.4f;
    p->f_08 = 0;
}
