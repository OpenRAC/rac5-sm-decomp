extern int func_0245D0(int, int);
extern int func_023760(unsigned int slot, unsigned int level, int index);

void func_0237B8(int first, int second)
{
    int value = func_0245D0(first, second);
    func_023760(first, value + 1, second);
}
