extern int func_027298(void);
extern int func_026410(int offset, unsigned char mask);

int func_027658(void)
{
    if (func_027298() == 0)
        return 1;
    return func_026410(0x9e, 0xff);
}
