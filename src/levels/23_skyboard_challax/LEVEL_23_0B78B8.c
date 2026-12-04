extern int func_123C28(int);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);

void func_0B78B8(int a)
{
    int first = func_123C28(a);
    int second = func_123C28(0x30b);
    int third = func_123C28(0x218);
    func_0CDD80(3, (const char *)first, (const char *)second, (const char *)third);
}
