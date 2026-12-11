/* USA LEVEL_03.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_1D1C40.c
   (LEVEL_01.REL 0x1D1C40), placed at 0x1EBB38..+68. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* Candidate for LEVEL_01.REL:0x1D1C40.
 * Forwards three values with a module context and two local records.
 * The helper's ownership and argument types remain provisional.
 */
extern void *D_0022250C;
extern unsigned char D_002224D8[];
extern unsigned char D_002224F8[];
extern void func_1E1E28(void *, void *, void *, void *, void *, void *);

void func_1D1C40(void *first, void *second, void *third)
{
    func_1E1E28(D_0022250C, first, second,
                D_002224D8, D_002224F8, third);
}
