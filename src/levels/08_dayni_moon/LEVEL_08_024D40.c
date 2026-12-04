extern int func_025B58(int, int);
extern int func_024CE8(unsigned int slot, unsigned int level, int index);

void func_024D40(int first, int second)
{
    int value = func_025B58(first, second);
    func_024CE8(first, value + 1, second);
}
