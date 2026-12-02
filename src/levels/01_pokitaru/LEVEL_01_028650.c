extern int func_028290(void);
extern int func_027408(int offset, unsigned char mask);

int func_028650(void)
{
    if (func_028290() == 0)
        return 1;
    return func_027408(0x9e, 0xff);
}
