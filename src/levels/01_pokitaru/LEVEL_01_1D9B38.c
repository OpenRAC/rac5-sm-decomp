/* LEVEL_01:0x1D9B38. Forwards three arguments using the module's context and two local records. */
extern void *D_00209644;
extern unsigned char D_00209610[];
extern unsigned char D_00209630[];
extern void func_1D1690(void *, void *, void *, void *, void *, void *);

void func_1D9B38(void *first, void *second, void *third)
{
    func_1D1690(D_00209644, first, second, D_00209610, D_00209630, third);
}
