/* RAC5 role
 * Symbol: func_143168
 * Name: AnnounceCrownHolder
 * Kind: inferred
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Uses 0x18DA for the current player or inserts the other player's name into
 *   0x18AE and displays it for 75 frames.
 * Evidence: The event compares player pointers and passes the new display ID to
 *   func_115560. The nearby CrownDM routines suggest a crown change.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x144418
 */
#include "multiplayer_display_notice_types.h" /* sha256: 4919dd41ad19bb62d2497d5a1323dbbac68005a5ab169ade2d00b00a7afd72d2 */

void func_143168(Object *object, DisplayEvent *event)
{
    Context *context = object->context;
    if (context->flags & 1) {
        if (context->player == event->player) {
            func_0A7FA8(D_001D3660, (void *)0x18DA);
        } else {
            char *name = func_1165C8(event->player);
            char *buffer = D_002E4B58;
            const char *format = func_10F330(0x18AE);
            sprintf(buffer, format, name != 0 ? name : D_001D3670);
            func_115560(event->player->display_id);
            func_0A8098(buffer, 0, (void *)0x4B);
        }
    }
}
