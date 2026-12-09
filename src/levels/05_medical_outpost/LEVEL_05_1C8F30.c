/* USA LEVEL_05.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_1D1C40.c
   (LEVEL_01.REL 0x1D1C40), placed at 0x1C8F30..+68. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* Candidate for LEVEL_01.REL:0x1D1C40.
 * Forwards three values with a module context and two local records.
 * The helper's ownership and argument types remain provisional.
 */
extern void *D_001F85BC;
extern unsigned char D_001F8588[];
extern unsigned char D_001F85A8[];
extern void func_1C0A88(void *, void *, void *, void *, void *, void *);

void func_1D1C40(void *first, void *second, void *third)
{
    func_1C0A88(D_001F85BC, first, second,
                D_001F8588, D_001F85A8, third);
}
