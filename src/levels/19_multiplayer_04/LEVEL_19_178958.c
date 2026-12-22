/* RAC5 role
 * Symbol: func_178958
 * Name: MarkSlotDone
 * Kind: inferred
 * Subsystem: Multiplayer / Objects
 * Confidence: medium
 * Behavior: Clears the handle of one slot of an object and marks the slot as
 *   done. When all slots are done, shuts the object down with func_06F9A8 and
 *   informs its owner with func_129988 when there is one.
 * Evidence: func_179610 returns 0 while one of the slot marks is still 0.
 *   func_129988 sets the state of an object from a category. The kind of
 *   object is not identified.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x178958; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x178958 */
extern int func_179610(unsigned char *);
extern void func_06F9A8(void *, int);
extern void func_129988(void *);

typedef struct Slot {
    int pad_00;
    int value;
    char pad_08[12];
} Slot;

void func_178958(unsigned char *state, int index)
{
    unsigned char *base = *(unsigned char **)(state + 0x58);
    unsigned int off = index * sizeof(Slot);

    *(int *)(base + off + 4) = -1;
    *(base + index + 0x84) = 1;
    if (func_179610(state) != 0) {
        void *item;
        func_06F9A8(state, 1);
        item = *(void **)(base + 0x80);
        if (item != 0)
            func_129988(item);
    }
}
