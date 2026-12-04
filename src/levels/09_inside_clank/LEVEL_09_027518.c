extern int func_026410(int offset, unsigned char mask);
extern void func_026488(int, int, int);

int func_027518(unsigned int value)
{
    unsigned int previous = func_026410(0x89, 0xff);
    if (value > previous)
        return 0;
    func_026488(0x89, (previous - value) & 0xff, 0xff);
    return 1;
}
