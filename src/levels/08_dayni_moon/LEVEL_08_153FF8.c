extern void *func_154CE8(void *o, int idx);
extern int func_027A30(int offset, unsigned char mask);

int func_153FF8(void *o, int idx)
{
    void *value = func_154CE8(o, idx);
    return func_027A30((int)value, 0xff);
}
