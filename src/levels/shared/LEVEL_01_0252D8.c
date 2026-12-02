/*
 * USA LEVEL_01.REL:0x0252D8.
 * The slot check precedes selection of the gadget database bank.
 * The original lookup passes both arguments to the record accessor
 * and reads the upgrade word at byte offset 0x3C.
 */
extern int func_024628(int slot, int bank);

int func_0252D8(int slot, int bank)
{
    if ((unsigned int)slot < 25)
        return *(int *)(func_024628(slot, bank) + 0x3c);
    return -1;
}
