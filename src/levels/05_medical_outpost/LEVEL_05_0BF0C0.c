extern int func_12DE28(int);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);

void func_0BF0C0(int a)
{
    int first = func_12DE28(a);
    int second = func_12DE28(0x30b);
    int third = func_12DE28(0x218);
    func_0D54F8(3, (const char *)first, (const char *)second, (const char *)third);
}
