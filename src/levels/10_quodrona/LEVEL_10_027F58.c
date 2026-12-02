extern int func_027B98(void);
extern int func_026CE8(int offset, unsigned char mask);

int func_027F58(void)
{
    if (func_027B98() == 0)
        return 1;
    return func_026CE8(0x9e, 0xff);
}
