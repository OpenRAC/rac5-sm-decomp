extern int func_024F58(int, int);
extern int func_0240E8(unsigned int slot, unsigned int level, int index);

void func_024140(int first, int second)
{
    int value = func_024F58(first, second);
    func_0240E8(first, value + 1, second);
}
