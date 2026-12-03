extern int func_1439E8(int);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);

void func_0CBA40(int a)
{
    int first = func_1439E8(a);
    int second = func_1439E8(0x30b);
    int third = func_1439E8(0x218);
    func_0E1F10(3, (const char *)first, (const char *)second, (const char *)third);
}
