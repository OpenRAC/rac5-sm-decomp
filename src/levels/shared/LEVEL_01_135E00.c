/* RAC5 role
 * Symbol: func_135E00
 * Name: ReturnZeroForThree
 * Kind: descriptive
 * Subsystem: Objects / Empty hooks
 * Confidence: high
 * Behavior: Does nothing and returns 0. The three arguments, pointers or an
 *   owner and a kind at the known calls, are not read.
 * Evidence: The body is only the return of 0. LEVEL_01:0x1A8288, the damage
 *   function of the shield charger, calls two such functions where a reflected
 *   shot of a certain kind would start again, and LEVEL_16:0x181928, the
 *   ground strike of a melee object, calls three of them with the player, a
 *   point and the object that was hit. These modules leave the effect out.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x135E00, LEVEL_01.REL + 0x135FB0,
 *   LEVEL_02.REL + 0x13C1B0 and 35 more placements of this source; 514
 *   complete USA placements share this behavior
 */

/* LEVEL_01.REL:0x135E00 */
int func_135E00(void *first, void *second, void *third)
{
    return 0;
}
