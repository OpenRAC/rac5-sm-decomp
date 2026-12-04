/* LEVEL_19:0x0B7848 -- placement copy of LEVEL_16_0B7F70.c: fetches three handles, passes them to a helper, then calls a second helper. */
int func_10F9D0(int id);
void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
void func_0C5F58(int a);

void func_0B7848(void)
{
    int h1;
    int h2;
    int h3;

    h1 = func_10F9D0(0xA4D);
    h2 = func_10F9D0(0x30B);
    h3 = func_10F9D0(0x218);
    func_0C5F20(3, (const char *)h1, (const char *)h2, (const char *)h3);
    func_0C5F58(10);
}
