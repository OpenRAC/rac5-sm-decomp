/* RAC5 role
 * Symbol: func_125018
 * Name: GetStateTextId
 * Kind: inferred
 * Subsystem: Memory card / Messages
 * Confidence: medium
 * Behavior: Reads the state number of the record that D_001DA44C points to
 *   and returns one of the six consecutive ids 0xA41 to 0xA46 for the states
 *   10 to 15. Any other state gives 0xA45.
 * Evidence: The switch covers exactly the states 10 to 15 through a
 *   six-entry table. The neighbouring functions use D_001DA44C with
 *   MEMCARD_Busy__Fv. That the ids name messages is not confirmed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x125018
 */
struct Context {
    char pad00[0xA0];
    int option;
};

extern struct Context *D_001DA44C;

int func_125018(void)
{
    switch (D_001DA44C->option) {
    case 10:
        return 0xA41;
    case 11:
        return 0xA42;
    case 12:
        return 0xA43;
    case 13:
        return 0xA44;
    case 14:
        return 0xA45;
    case 15:
        return 0xA46;
    }
    return 0xA45;
}
