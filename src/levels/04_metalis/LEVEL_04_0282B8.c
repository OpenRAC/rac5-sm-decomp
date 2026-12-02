extern int func_027EF8(void);
extern int func_027098(int offset, unsigned char mask);

int func_0282B8(void)
{
    if (func_027EF8() == 0)
        return 1;
    return func_027098(0x9e, 0xff);
}
