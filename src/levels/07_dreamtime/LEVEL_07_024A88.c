extern int func_0258A0(int, int);
extern int func_024A30(unsigned int slot, unsigned int level, int index);

void func_024A88(int first, int second)
{
    int value = func_0258A0(first, second);
    func_024A30(first, value + 1, second);
}
