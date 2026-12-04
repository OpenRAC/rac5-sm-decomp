extern int func_13E930(int);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);

void func_0C6330(int a)
{
    int first = func_13E930(a);
    int second = func_13E930(0x30b);
    int third = func_13E930(0x218);
    func_0DC800(3, (const char *)first, (const char *)second, (const char *)third);
}
