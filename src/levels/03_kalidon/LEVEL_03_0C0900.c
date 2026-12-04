extern int func_130878(int);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);

void func_0C0900(int a)
{
    int first = func_130878(a);
    int second = func_130878(0x30b);
    int third = func_130878(0x218);
    func_0D6D38(3, (const char *)first, (const char *)second, (const char *)third);
}
