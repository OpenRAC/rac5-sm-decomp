extern int func_0288B8(void);
extern int func_027A30(int offset, unsigned char mask);

int func_028C78(void)
{
    if (func_0288B8() == 0)
        return 1;
    return func_027A30(0x9e, 0xff);
}
