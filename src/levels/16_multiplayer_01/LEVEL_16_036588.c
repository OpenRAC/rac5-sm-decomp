/* RAC5 role
 * Symbol: func_036588
 * Name: RemoveSlotObject
 * Kind: descriptive
 * Subsystem: Multiplayer / Player equipment
 * Confidence: high
 * Behavior: Removes the object in one slot of a table: shuts it down with
 *   func_06F940, ends it with func_06FA20, clears the slot and refreshes the
 *   slot with func_0361D0. Does nothing for an empty slot.
 * Evidence: The slot is chosen by the second argument. The single-player
 *   version of this function is called when the equipment byte of a slot is
 *   zero.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x036588; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x036588 */
typedef struct Obj { char pad00[0x5B8]; char *tab[1]; } Obj;
extern void func_06F940(char *a0, int a1);
extern void func_06FA20(char *record);
extern void func_0361D0(char *string, void *object, int flag);
void func_036588(Obj *o, int i)
{
    char **slot;
    char **tab;
    int off;
    off = i * 4;
    tab = o->tab;
    slot = (char **)((char *)tab + off);
    if (*slot != 0) {
        func_06F940(*slot, 1);
        func_06FA20(*slot);
        *slot = 0;
        func_0361D0((char *)o, (void *)i, 1);
    }
}
