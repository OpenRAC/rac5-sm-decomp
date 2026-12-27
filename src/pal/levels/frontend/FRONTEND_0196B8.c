/* RAC5 role
 * Symbol: func_0196B8
 * Name: GetLanguageLoadEntry
 * Kind: inferred
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Return the load entry for a language index below 13 and fall back to entry
 *   zero otherwise.
 * Evidence: func_019860 passes the result to the loader func_001240. The index comes from
 *   the language setting used by func_01FFC0. The extra entry is unexplained.
 * Scope: SCES_550.19, FRONTEND.REL + 0x01A830
 */
extern int D_00305A0[];

int func_0196B8(unsigned int idx)
{
    if (idx >= 13)
        return D_00305A0[0];
    return D_00305A0[idx];
}
