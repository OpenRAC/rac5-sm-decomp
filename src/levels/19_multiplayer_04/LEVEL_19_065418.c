/* RAC5 role
 * Symbol: func_065418
 * Name: ApplyPresetToObject
 * Kind: inferred
 * Subsystem: Combat / Damage
 * Confidence: medium
 * Behavior: Reads the amount and the last value of one row of the table
 *   D_001CEE28 and calls func_065260 with the object, two passed values, these
 *   two and a float.
 * Evidence: The table has 16-byte rows with the damage presets. A caller
 *   passes row 0x52, the float 0, a kind and an owner after an explosion. What
 *   func_065260 does with the values is not described here.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x065418; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x065418 */
typedef struct {
    int w00;
    float f04;
    int w08;
    int w0C;
} Rec;

extern Rec D_001CEE28;

void func_065260(int a0, int a1, int a2, int a3, float f, float g);

void func_065418(int a0, int index, int b1, int b2, float f)
{
    Rec *p = &D_001CEE28 + index;

    func_065260(a0, b1, b2, p->w0C, p->f04, f);
}
