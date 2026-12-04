extern int func_10F330(int);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);

void func_0AFFD0(int a)
{
    int first = func_10F330(a);
    int second = func_10F330(0x30b);
    int third = func_10F330(0x218);
    func_0C6648(3, (const char *)first, (const char *)second, (const char *)third);
}
