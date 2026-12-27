/* RAC5 role
 * Symbol: func_0F2768
 * Name: GetStateTextId
 * Kind: inferred
 * Subsystem: Memory card / Messages
 * Confidence: medium
 * Behavior: Reads the state number of the record that D_0015B9AC points to
 *   and returns one of the six consecutive ids 0xA41 to 0xA46 for the states
 *   10 to 15. Any other state gives 0xA45.
 * Evidence: The switch covers exactly the states 10 to 15 through a
 *   six-entry table. The neighbouring functions use D_0015B9AC with
 *   MEMCARD_Busy__Fv. That the ids name messages is not confirmed.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0F3990 and the identical LEVEL_21.REL
 */
struct Context {
    char pad00[0xA0];
    int option;
};

extern struct Context *D_0015B9AC;

int func_0F2768(void)
{
    switch (D_0015B9AC->option) {
    case 10:
        return 0x1A87;
    case 11:
        return 0x1A88;
    case 12:
        return 0x1A89;
    case 13:
        return 0x1A8A;
    case 14:
        return 0x1A8B;
    case 15:
        return 0x1A8C;
    }
    return 0x1A8B;
}
