/* RAC5 role
 * Symbol: func_14FF00
 * Name: SetThreeFieldDefaults
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Writes a packed colour, a float and a zero to the supplied record.
 * Evidence: The middle field receives 14.4. Its unit is unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x151220
 */

typedef struct {
    int f_00;
    float f_04;
    int f_08;
} Rec;

void func_14FF00(Rec *p)
{
    p->f_00 = (int)0xFF7FCCFF;
    p->f_04 = 14.3999996f;
    p->f_08 = 0;
}
