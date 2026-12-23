/* RAC5 role
 * Symbol: func_1429F0
 * Name: ArmorHelmet::update
 * Kind: recovered
 * Subsystem: Player / Armour helmet
 * Confidence: high
 * Behavior: Per-frame update of the helmet. When the flag 0x80 of the player
 *   is set, the helmet enters itself in draw slot 9.
 * Evidence: The class table of the module names this function as the update
 *   callback of ArmorHelmet. func_09A700 registers a draw callback with its
 *   object, and func_1428F8 draws the helmet with its own color. What the flag
 *   of the player means is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1429F0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1429F0 */
typedef struct Rec {
    char *first;
} Rec;

extern void func_1428F8(int view, void *object);
extern void func_09A700(int kind, void (*handler)(int view, void *object), void *context, int arg);

void func_1429F0(char *object)
{
    Rec *rec = *(Rec **)(object + 0x58);
    if (*(long *)(rec->first + 0x968) & 0x80)
        func_09A700(9, func_1428F8, object, 0);
}
