extern int func_0F1378(int);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);

void func_0A1160(int a)
{
    int first = func_0F1378(a);
    int second = func_0F1378(0x30b);
    int third = func_0F1378(0x218);
    func_0B7590(3, (const char *)first, (const char *)second, (const char *)third);
}
