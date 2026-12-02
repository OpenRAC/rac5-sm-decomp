extern int func_0251A8(int, int);
extern int func_024338(unsigned int slot, unsigned int level, int index);

void func_024390(int first, int second)
{
    int value = func_0251A8(first, second);
    func_024338(first, value + 1, second);
}
