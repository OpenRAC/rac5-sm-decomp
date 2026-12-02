extern int func_022148(void);
extern int func_0213F8(int offset, unsigned char mask);

int func_022458(void)
{
    if (func_022148() == 0)
        return 1;
    return func_0213F8(0x9e, 0xff);
}
