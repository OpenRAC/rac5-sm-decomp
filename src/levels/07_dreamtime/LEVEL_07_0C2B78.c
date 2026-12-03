extern int func_1354B0(int);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);

void func_0C2B78(int a)
{
    int first = func_1354B0(a);
    int second = func_1354B0(0x30b);
    int third = func_1354B0(0x218);
    func_0D8FB0(3, (const char *)first, (const char *)second, (const char *)third);
}
