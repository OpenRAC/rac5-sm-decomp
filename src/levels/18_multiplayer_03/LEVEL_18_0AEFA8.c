extern int func_10DFE0(int);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);

void func_0AEFA8(int a)
{
    int first = func_10DFE0(a);
    int second = func_10DFE0(0x30b);
    int third = func_10DFE0(0x218);
    func_0C5620(3, (const char *)first, (const char *)second, (const char *)third);
}
