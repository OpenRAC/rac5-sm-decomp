extern int func_128B80(int);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);

void func_0BB418(int a)
{
    int first = func_128B80(a);
    int second = func_128B80(0x30b);
    int third = func_128B80(0x218);
    func_0D1850(3, (const char *)first, (const char *)second, (const char *)third);
}
