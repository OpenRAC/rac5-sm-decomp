/* LEVEL_17:0x0B7668 -- placement copy of LEVEL_16_0B8128.c: fetches three handles from one helper, then passes them with a constant to two helpers. */
extern int func_10E8A8(int id);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a0);

void func_0B7668(void)
{
    int r1;
    int r2;
    int r3;

    r1 = func_10E8A8(0x6E7);
    r2 = func_10E8A8(0x9FE);
    r3 = func_10E8A8(0x218);
    func_0C5B88(3, (const char *)r1, (const char *)r2, (const char *)r3);
    func_0C5BC0(10);
}
