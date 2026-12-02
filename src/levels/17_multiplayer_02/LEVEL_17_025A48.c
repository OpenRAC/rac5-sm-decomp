extern int func_0257E0(void);
extern int func_024828(int offset, unsigned char mask);

int func_025A48(void)
{
    if (func_0257E0() == 0)
        return 1;
    return func_024828(0x9e, 0xff);
}
