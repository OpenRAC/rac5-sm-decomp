extern void *func_14FC50(void *o, int idx);
extern int func_027098(int offset, unsigned char mask);

int func_14EF60(void *o, int idx)
{
    void *value = func_14FC50(o, idx);
    return func_027098((int)value, 0xff);
}
