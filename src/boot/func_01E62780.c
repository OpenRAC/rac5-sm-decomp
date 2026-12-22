/* RAC5 role
 * Symbol: func_01E62780
 * Name: SelectMemcardSlot
 * Kind: descriptive
 * Subsystem: Memory card / State
 * Confidence: high
 * Behavior: Stores the selected memory card slot in the shared state. An index
 *   above 3 is stored as -1.
 * Evidence: MEMCARD_Init__FP12tMEMCARD_CMD and MEMCARD_Update__Fv call this
 *   body. The state pointer is memcard_unk1EDC7B8 and the slot stands at
 *   offset 0xDC.
 * Scope: SCUS_976.15, BOOT 0x01E62780, one placement
 */

/* USA boot 0x01E62780, 28 bytes. The pointer is read before the index is
 * limited.
 */
struct MemcardState {
    unsigned char before_selected[0xDC];
    int selected;
};

extern struct MemcardState *memcard_unk1EDC7B8;

void func_01E62780(int slot)
{
    struct MemcardState *state = memcard_unk1EDC7B8;

    if (slot >= 4)
        slot = -1;
    state->selected = slot;
}
