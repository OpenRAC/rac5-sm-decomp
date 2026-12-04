extern char *func_10F330(int);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int);

void func_0B80F0(void)
{
    const char *value = func_10F330(0xa1e);
    func_0C6648(0, value, 0, 0);
    func_0C6680(0x5a);
}
