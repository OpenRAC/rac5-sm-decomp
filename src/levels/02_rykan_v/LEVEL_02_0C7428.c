extern int func_138860(int);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);

void func_0C7428(int a)
{
    int first = func_138860(a);
    int second = func_138860(0x30b);
    int third = func_138860(0x218);
    func_0DD8E0(3, (const char *)first, (const char *)second, (const char *)third);
}
