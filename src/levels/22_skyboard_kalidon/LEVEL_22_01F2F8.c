extern int func_0200B8(int, int);
extern int func_01F2A0(unsigned int slot, unsigned int level, int index);

void func_01F2F8(int first, int second)
{
    int value = func_0200B8(first, second);
    func_01F2A0(first, value + 1, second);
}
