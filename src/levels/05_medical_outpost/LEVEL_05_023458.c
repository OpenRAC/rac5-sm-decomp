extern int func_024270(int, int);
extern int func_023400(unsigned int slot, unsigned int level, int index);

void func_023458(int first, int second)
{
    int value = func_024270(first, second);
    func_023400(first, value + 1, second);
}
