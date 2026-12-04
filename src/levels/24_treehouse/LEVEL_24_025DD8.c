extern int func_025AC8(void);
extern int func_024D38(int offset, unsigned char mask);

int func_025DD8(void)
{
    if (func_025AC8() == 0)
        return 1;
    return func_024D38(0x9e, 0xff);
}
