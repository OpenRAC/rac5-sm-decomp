extern int func_12B448(int);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);

void func_0BDDC8(int a)
{
    int first = func_12B448(a);
    int second = func_12B448(0x30b);
    int third = func_12B448(0x218);
    func_0D4200(3, (const char *)first, (const char *)second, (const char *)third);
}
