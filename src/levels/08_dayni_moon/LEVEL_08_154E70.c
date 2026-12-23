/* RAC5 role
 * Symbol: func_154E70
 * Name: ArmorHelmet::update
 * Kind: recovered
 * Subsystem: Player / Armour helmet
 * Confidence: high
 * Behavior: Per-frame update of the helmet. When the flag 0x80 of the player
 *   is set, the helmet enters itself in draw slot 9.
 * Evidence: The class table of the module names this function as the update
 *   callback of ArmorHelmet. func_0A27A0 registers a draw callback with its
 *   object, and func_154D78 draws the helmet with its own color. What the flag
 *   of the player means is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x154E70; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x154E70 */
typedef struct Rec {
    char *first;
} Rec;

extern void func_154D78(int view, void *object);
extern void func_0A27A0(int kind, void (*handler)(int view, void *object), void *context, int arg);

void func_154E70(char *object)
{
    Rec *rec = *(Rec **)(object + 0x58);
    if (*(long *)(rec->first + 0x968) & 0x80)
        func_0A27A0(9, func_154D78, object, 0);
}
