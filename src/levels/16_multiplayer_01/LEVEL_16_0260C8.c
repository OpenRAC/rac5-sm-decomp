extern int func_025E60(void);
extern int func_024EA8(int offset, unsigned char mask);

int func_0260C8(void)
{
    if (func_025E60() == 0)
        return 1;
    return func_024EA8(0x9e, 0xff);
}
