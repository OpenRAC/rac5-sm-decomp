extern int func_0270A8(void);
extern int func_026148(int offset, unsigned char mask);

int func_027468(void)
{
    if (func_0270A8() == 0)
        return 1;
    return func_026148(0x9e, 0xff);
}
