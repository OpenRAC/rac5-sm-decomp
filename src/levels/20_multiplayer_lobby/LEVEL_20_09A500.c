extern int func_0E2118(int);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);

void func_09A500(int a)
{
    int first = func_0E2118(a);
    int second = func_0E2118(0x30b);
    int third = func_0E2118(0x218);
    func_0B0B78(3, (const char *)first, (const char *)second, (const char *)third);
}
