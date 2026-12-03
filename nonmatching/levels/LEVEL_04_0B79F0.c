/* USA LEVEL_04.REL:0x0B79F0, 172-byte update for four timer slots.
 * Pinned GNU EE links this single-record form to 128 bytes and first
 * differs at +0x04. The separate field-view form links to 124 bytes,
 * also differing first at +0x04. The retail loop keeps independent
 * stepping pointers and indexed clamp accesses. Reopen after
 * identifying how the original code expressed the two field views.
 * No matching credit.
 */
typedef struct {
    int timer;
    int intensity;
    char pad_08[12];
} Slot;

extern Slot D_00342188[];

void func_0B79F0(void)
{
    unsigned int i;
    Slot *slot = D_00342188;

    for (i = 0; i < 4; i++, slot++) {
        if (slot->timer != 0)
            slot->timer--;
        if (slot->timer == 0)
            slot->intensity -= 8;
        else
            slot->intensity += 8;
        if (D_00342188[i].intensity > 255)
            D_00342188[i].intensity = 255;
        if (D_00342188[i].intensity < 0)
            D_00342188[i].intensity = 0;
    }
}
