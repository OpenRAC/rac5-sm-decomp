extern int func_022980(void);
extern int func_021A20(int offset, unsigned char mask);

int func_022BE8(void)
{
    if (func_022980() == 0)
        return 1;
    return func_021A20(0x9e, 0xff);
}
