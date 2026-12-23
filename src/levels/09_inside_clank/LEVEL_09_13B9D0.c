/* RAC5 role
 * Symbol: func_13B9D0
 * Name: ArmorHelmet::update
 * Kind: recovered
 * Subsystem: Player / Armour helmet
 * Confidence: high
 * Behavior: Per-frame update of the helmet. When the flag 0x80 of the player
 *   is set, the helmet enters itself in draw slot 9.
 * Evidence: The class table of the module names this function as the update
 *   callback of ArmorHelmet. func_096FB0 registers a draw callback with its
 *   object, and func_13B8D8 draws the helmet with its own color. What the flag
 *   of the player means is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x13B9D0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x13B9D0 */
typedef struct Rec {
    char *first;
} Rec;

extern void func_13B8D8(int view, void *object);
extern void func_096FB0(int kind, void (*handler)(int view, void *object), void *context, int arg);

void func_13B9D0(char *object)
{
    Rec *rec = *(Rec **)(object + 0x58);
    if (*(long *)(rec->first + 0x968) & 0x80)
        func_096FB0(9, func_13B8D8, object, 0);
}
