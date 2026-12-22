/* RAC5 role
 * Symbol: func_1E5E98
 * Name: UnpackModelColorState
 * Kind: inferred
 * Subsystem: Rendering / Model state
 * Confidence: medium
 * Behavior: Refreshes the derived values of a state record: stores the low
 *   24 bits of the packed word at 0x08, the top byte of that word as a float
 *   and the reciprocal of the first float. The second argument is not read.
 * Evidence: The callers pass the packed word that they have just changed, or
 *   a key that they combine from a table value, as the second argument. The
 *   meaning of the low 24 bits is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1E5E98, LEVEL_02.REL + 0x1FAB30,
 *   LEVEL_03.REL + 0x1FE528 and 11 more placements of this source; 14 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1E5E98 */
typedef struct {
    float f_00;
    char pad0[4];
    unsigned f_08;
    float f_0C;
    unsigned f_10;
    float f_14;
} Obj;

void func_1E5E98(Obj *a0, unsigned int unused)
{
    unsigned v = a0->f_08;

    a0->f_10 = v & 0xFFFFFF;
    a0->f_0C = 1.0f / a0->f_00;
    a0->f_14 = (float)((v >> 24) & 0xFF);
}
