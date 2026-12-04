extern char *func_10F9D0(int);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int);

void func_0B79C8(void)
{
    const char *value = func_10F9D0(0xa1e);
    func_0C5F20(0, value, 0, 0);
    func_0C5F58(0x5a);
}
