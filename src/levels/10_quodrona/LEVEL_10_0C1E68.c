extern int func_130310(int);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);

void func_0C1E68(int a)
{
    int first = func_130310(a);
    int second = func_130310(0x30b);
    int third = func_130310(0x218);
    func_0D8390(3, (const char *)first, (const char *)second, (const char *)third);
}
