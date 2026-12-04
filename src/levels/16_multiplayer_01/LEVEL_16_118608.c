/* USA LEVEL_16.REL [0x118608, 0x118644).
 * The pinned GNU EE -O2 -G0 route and SN linker reproduce all 60 bytes.
 * The countdown store precedes the resets of player slots 0 and 1.
 * Reconcile the indexed reset wrapper at both placements and regenerate
 * the affected source-role evidence before the complete-program gate.
 */

extern int D_001B84EC;
extern void func_0A4988(int player_index);

void func_118608(int countdown)
{
    unsigned int player_index;

    D_001B84EC = countdown;
    for (player_index = 0; player_index < 2; ++player_index)
        func_0A4988(player_index);
}
