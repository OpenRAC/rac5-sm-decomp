/* RAC5 role
 * Symbol: func_13EA58
 * Name: DisplayPlayerNotice
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Selects a local notice or formats a notice with the other
 *   player name.
 * Evidence: The player comparison separates a direct message from a
 *   formatted one. The event type is uncertain.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x13FCF8
 */
#define D_001D3660 D_001D42D0
#define func_0A7FA8 func_0A6F80
#define func_1165C8 func_115370
#define D_002E4B58 D_002E4DE8
#define func_10F330 func_10DFE0
#define D_001D3670 D_001D42E0
#define func_115560 func_114308
#define func_0A8098 func_0A7070
#include "multiplayer_display_notice_types.h" /* sha256: 4919dd41ad19bb62d2497d5a1323dbbac68005a5ab169ade2d00b00a7afd72d2 */

void func_13EA58(Object *object, DisplayEvent *event)
{
    Context *context = object->context;
    if (context->flags & 1) {
        if (context->player == event->player) {
            func_0A6F80(D_001D42D0, (void *)0x18DA);
        } else {
            char *name = func_115370(event->player);
            char *buffer = D_002E4DE8;
            const char *format = func_10DFE0(0x18AE);
            sprintf(buffer, format, name != 0 ? name : D_001D42E0);
            func_114308(event->player->display_id);
            func_0A7070(buffer, 0, (void *)0x4B);
        }
    }
}
