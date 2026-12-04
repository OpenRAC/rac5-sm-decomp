extern int func_025410(void);
extern int func_024458(int offset, unsigned char mask);

int func_025678(void)
{
    if (func_025410() == 0)
        return 1;
    return func_024458(0x9e, 0xff);
}
