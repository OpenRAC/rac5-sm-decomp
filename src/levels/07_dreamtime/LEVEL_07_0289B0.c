extern int func_0285F0(void);
extern int func_027768(int offset, unsigned char mask);

int func_0289B0(void)
{
    if (func_0285F0() == 0)
        return 1;
    return func_027768(0x9e, 0xff);
}
