/* RAC5 role
 * Symbol: func_021240
 * Name: GetStateTextId
 * Kind: inferred
 * Subsystem: Memory card / Messages
 * Confidence: medium
 * Behavior: Reads the state number of the record that D_00032814 points to
 *   and returns one of the six consecutive ids 0x1A87 to 0x1A8C for the states
 *   10 to 15. Any other state gives 0x1A8B.
 * Evidence: The switch covers exactly the states 10 to 15 through a
 *   six-entry table. The neighbouring functions use D_00032814 with
 *   MEMCARD_Busy__Fv. That the ids name messages is not confirmed.
 * Scope: SCES_550.19, FRONTEND.REL + 0x022370
 */
struct Context {
    char pad00[0xA0];
    int option;
};

extern struct Context *D_00032814;

int func_021240(void)
{
    switch (D_00032814->option) {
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
