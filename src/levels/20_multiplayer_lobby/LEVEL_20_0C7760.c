/* RAC5 role
 * Symbol: func_0C7760
 * Name: ForwardRecord
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: Passes its record argument to func_075930 and returns nothing.
 * Evidence: This function adds no work of its own. The only known caller
 *   passes a beam record. Why both entry points exist is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0C7760; 88 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0C7760 */
extern void func_075930(char *record);

void func_0C7760(char *record)
{
    func_075930(record);
}
