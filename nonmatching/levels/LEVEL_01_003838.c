/* USA LEVEL_01.REL:0x003838, 76 bytes.
 * Pinned GNU EE compiler and assembler with -fno-schedule-insns.
 * 76 linked bytes, 4 differing words from +0x04.
 * The slot setter takes both float inputs, as in the accepted callee.
 * Revisit the first integer argument's lifetime and the slot address setup.
 */
extern unsigned char *D_001EF254;
extern void func_0035D0(void *slot, float x, float y, int first, int second);

void func_003838(int first, int second, float x, float y)
{
    void *slot = D_001EF254 + 0xB4;
    func_0035D0(slot, x, y, first, second);
    *(float *)(D_001EF254 + 0xC8) = x;
}
