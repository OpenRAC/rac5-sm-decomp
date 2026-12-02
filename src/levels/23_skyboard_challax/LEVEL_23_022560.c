extern int func_023320(int, int);
extern int func_022508(unsigned int slot, unsigned int level, int index);

void func_022560(int first, int second)
{
    int value = func_023320(first, second);
    func_022508(first, value + 1, second);
}
