extern int func_127FB0(int);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);

void func_0BA3E0(int a)
{
    int first = func_127FB0(a);
    int second = func_127FB0(0x30b);
    int third = func_127FB0(0x218);
    func_0D08A8(3, (const char *)first, (const char *)second, (const char *)third);
}
