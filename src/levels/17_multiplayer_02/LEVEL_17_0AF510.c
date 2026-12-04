extern int func_10E8A8(int);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);

void func_0AF510(int a)
{
    int first = func_10E8A8(a);
    int second = func_10E8A8(0x30b);
    int third = func_10E8A8(0x218);
    func_0C5B88(3, (const char *)first, (const char *)second, (const char *)third);
}
