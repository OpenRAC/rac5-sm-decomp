extern int func_025FC0(void);
extern int func_025160(int offset, unsigned char mask);

int func_026380(void)
{
    if (func_025FC0() == 0)
        return 1;
    return func_025160(0x9e, 0xff);
}
