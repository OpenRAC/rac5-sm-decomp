/* USA boot. SDK991111 links 28 of 28 body bytes. Five instruction words
   differ from +0x4 through the store; the conditional move now matches
   in kind. Revisit lifetimes for the condition and the state pointer. */
/* Store the memory-card slot selector, mapping indices above three to -1. */
struct MemcardState {
    unsigned char before_selected[0xDC];
    int selected;
};

extern struct MemcardState *memcard_unk1EDC7B8;

void func_01E62780(int slot)
{
    int selected = -1;
    int valid = slot < 4;
    if (valid != 0)
        selected = slot;
    memcard_unk1EDC7B8->selected = selected;
}
