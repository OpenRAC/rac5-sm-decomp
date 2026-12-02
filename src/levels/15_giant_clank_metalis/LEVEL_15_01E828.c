extern int func_01F5E8(int, int);
extern int func_01E7D0(unsigned int slot, unsigned int level, int index);

void func_01E828(int first, int second)
{
    int value = func_01F5E8(first, second);
    func_01E7D0(first, value + 1, second);
}
