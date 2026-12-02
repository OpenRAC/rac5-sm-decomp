extern int func_026840(void);
extern int func_0258B8(int offset, unsigned char mask);

int func_026C00(void)
{
    if (func_026840() == 0)
        return 1;
    return func_0258B8(0x9e, 0xff);
}
