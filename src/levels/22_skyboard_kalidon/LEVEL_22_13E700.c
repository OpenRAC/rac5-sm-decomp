/* USA LEVEL_22.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_1D1C40.c
   (LEVEL_01.REL 0x1D1C40), placed at 0x13E700..+68. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* Candidate for LEVEL_01.REL:0x1D1C40.
 * Forwards three values with a module context and two local records.
 * The helper's ownership and argument types remain provisional.
 */
extern void *D_00166F2C;
extern unsigned char D_00166EF8[];
extern unsigned char D_00166F18[];
extern void func_13CC80(void *, void *, void *, void *, void *, void *);

void func_1D1C40(void *first, void *second, void *third)
{
    func_13CC80(D_00166F2C, first, second,
                D_00166EF8, D_00166F18, third);
}
