extern int func_024C40(int, int);
extern int func_023DD0(unsigned int slot, unsigned int level, int index);

void func_023E28(int first, int second)
{
    int value = func_024C40(first, second);
    func_023DD0(first, value + 1, second);
}
