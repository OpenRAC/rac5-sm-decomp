extern int func_1324B0(int);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);

void func_0C0B18(int a)
{
    int first = func_1324B0(a);
    int second = func_1324B0(0x30b);
    int third = func_1324B0(0x218);
    func_0D6F50(3, (const char *)first, (const char *)second, (const char *)third);
}
