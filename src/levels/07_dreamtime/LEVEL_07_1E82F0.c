/* USA LEVEL_07.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_1D1C40.c
   (LEVEL_01.REL 0x1D1C40), placed at 0x1E82F0..+68. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* Candidate for LEVEL_01.REL:0x1D1C40.
 * Forwards three values with a module context and two local records.
 * The helper's ownership and argument types remain provisional.
 */
extern void *D_0021E31C;
extern unsigned char D_0021E2E8[];
extern unsigned char D_0021E308[];
extern void func_1DE5E0(void *, void *, void *, void *, void *, void *);

void func_1D1C40(void *first, void *second, void *third)
{
    func_1DE5E0(D_0021E31C, first, second,
                D_0021E2E8, D_0021E308, third);
}
