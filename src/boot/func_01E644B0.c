/* USA boot SCUS_976.15 at 0x01E644B0 (56 bytes).
 * Sets the card substate to 11 and clears all four slot status bytes,
 * starting with slot 3.
 * Isolated pinned GNU -O2 -G0 and SN link reproduce all 56 bytes.
 */
extern unsigned char memcard_region[];

void func_01E644B0(void)
{
    int slot;

    memcard_region[0x1B] = 11;
    for (slot = 3; slot >= 0; --slot) {
        memcard_region[0x50 + slot] = 0;
    }
}
