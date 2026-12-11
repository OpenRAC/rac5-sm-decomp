/* USA LEVEL_18.REL copy of the accepted LEVEL_01.REL source src/levels/shared/LEVEL_01_0252D8.c
   (LEVEL_01.REL 0x0252D8), placed at 0x022270..+48. Calls and data
   use this module's local addresses; the comments below describe the original. */
/*
 * USA LEVEL_01.REL:0x0252D8.
 * The slot check precedes selection of the gadget database bank.
 * The original lookup passes both arguments to the record accessor
 * and reads the upgrade word at byte offset 0x3C.
 */
extern int func_021710(int slot, int bank);

int func_0252D8(int slot, int bank)
{
    if ((unsigned int)slot < 25)
        return *(int *)(func_021710(slot, bank) + 0x3c);
    return -1;
}
