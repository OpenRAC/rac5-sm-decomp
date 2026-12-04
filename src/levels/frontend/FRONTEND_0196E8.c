int func_01F778(int);
void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);

void func_0196E8(void)
{
    int a = func_01F778(0x24F);
    int b = func_01F778(0x30B);
    int c = func_01F778(0x218);

    func_0140E0(3, (const char *)a, (const char *)b, (const char *)c);
}
