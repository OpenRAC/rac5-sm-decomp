extern int func_0239E0(int, int);
extern int func_022B70(unsigned int slot, unsigned int level, int index);

void func_022BC8(int first, int second)
{
    int value = func_0239E0(first, second);
    func_022B70(first, value + 1, second);
}
