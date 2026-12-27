/* RAC5 role
 * Symbol: func_019688
 * Name: GetLanguageLoadEntry
 * Kind: inferred
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Return the load entry for a language index below 13 and fall back to entry
 *   zero otherwise.
 * Evidence: func_019860 passes the result to the loader func_001240. The index comes from
 *   the language setting used by func_01FFC0. The extra entry is unexplained.
 * Scope: SCES_550.19, FRONTEND.REL + 0x01A800
 */
extern int D_00030588[];

int func_019688(unsigned int i)
{
    if (i >= 13)
        return D_00030588[0];
    return D_00030588[i];
}
