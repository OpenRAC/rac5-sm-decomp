extern int func_025C38(int, int);
extern int func_024DC8(unsigned int slot, unsigned int level, int index);

void func_024E20(int first, int second)
{
    int value = func_025C38(first, second);
    func_024DC8(first, value + 1, second);
}
