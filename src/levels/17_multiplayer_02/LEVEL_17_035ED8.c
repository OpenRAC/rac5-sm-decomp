/* RAC5 role
 * Symbol: func_035ED8
 * Name: RemoveSlotObject
 * Kind: descriptive
 * Subsystem: Multiplayer / Player equipment
 * Confidence: high
 * Behavior: Removes the object in one slot of a table: shuts it down with
 *   func_06FF78, ends it with func_070058, clears the slot and refreshes the
 *   slot with func_035B18. Does nothing for an empty slot.
 * Evidence: The slot is chosen by the second argument. The single-player
 *   version of this function is called when the equipment byte of a slot is
 *   zero.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x035ED8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x035ED8 */
typedef struct Obj { char pad00[0x5B8]; char *tab[1]; } Obj;
extern void func_06FF78(char *a0, int a1);
extern void func_070058(char *record);
extern void func_035B18(char *string, void *object, int flag);
void func_035ED8(Obj *o, int i)
{
    char **slot;
    char **tab;
    int off;
    off = i * 4;
    tab = o->tab;
    slot = (char **)((char *)tab + off);
    if (*slot != 0) {
        func_06FF78(*slot, 1);
        func_070058(*slot);
        *slot = 0;
        func_035B18((char *)o, (void *)i, 1);
    }
}
