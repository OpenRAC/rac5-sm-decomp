extern int func_028A78(void);
extern int func_027BF0(int offset, unsigned char mask);

int func_028E38(void)
{
    if (func_028A78() == 0)
        return 1;
    return func_027BF0(0x9e, 0xff);
}
