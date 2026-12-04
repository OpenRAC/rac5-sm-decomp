extern int func_022B28(void);
extern int func_021D98(int offset, unsigned char mask);

int func_022E38(void)
{
    if (func_022B28() == 0)
        return 1;
    return func_021D98(0x9e, 0xff);
}
