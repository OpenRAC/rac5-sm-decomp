extern int func_109980(int);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);

void func_0AEFC8(int a)
{
    int first = func_109980(a);
    int second = func_109980(0x30b);
    int third = func_109980(0x218);
    func_0C5490(3, (const char *)first, (const char *)second, (const char *)third);
}
