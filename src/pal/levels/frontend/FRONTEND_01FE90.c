/* RAC5 role
 * Symbol: func_01FE90
 * Name: GetLevelDescription
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: high
 * Behavior: Look up a level description for IDs 1 through 11 and use the HIG Treehouse
 *   text for ID 24. Return a default for missing entries.
 * Evidence: func_01FFC0 copies the result into the description table. ID 24 uses text
 *   0x190 and D_000326F8 marks a failed lookup.
 * Scope: SCES_550.19, FRONTEND.REL + 0x020FC0
 */
extern unsigned int D_00032780[];
extern char D_000326F8[];
extern void *D_0003274C;
extern void *func_01F778(unsigned int key);

void *func_01FE90(unsigned int id)
{
    void *r;

    if (id == 0)
        return D_0003274C;
    if (id == 0x18)
        return func_01F778(0x190);
    if (id < 12) {
        r = func_01F778(D_00032780[id]);
        if (r != (void *)D_000326F8)
            return r;
    }
    return D_0003274C;
}
