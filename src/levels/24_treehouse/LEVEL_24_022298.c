extern int func_023058(int, int);
extern int func_022240(unsigned int slot, unsigned int level, int index);

void func_022298(int first, int second)
{
    int value = func_023058(first, second);
    func_022240(first, value + 1, second);
}
