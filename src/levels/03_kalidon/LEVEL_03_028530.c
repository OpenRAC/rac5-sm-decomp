extern int func_028170(void);
extern int func_0272E8(int offset, unsigned char mask);

int func_028530(void)
{
    if (func_028170() == 0)
        return 1;
    return func_0272E8(0x9e, 0xff);
}
