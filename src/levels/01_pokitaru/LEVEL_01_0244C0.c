extern int func_0252D8(int, int);
extern int func_024468(unsigned int slot, unsigned int level, int index);

void func_0244C0(int first, int second)
{
    int value = func_0252D8(first, second);
    func_024468(first, value + 1, second);
}
