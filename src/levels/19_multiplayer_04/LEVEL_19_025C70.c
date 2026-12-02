extern int func_025A08(void);
extern int func_024A50(int offset, unsigned char mask);

int func_025C70(void)
{
    if (func_025A08() == 0)
        return 1;
    return func_024A50(0x9e, 0xff);
}
