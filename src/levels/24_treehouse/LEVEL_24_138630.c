extern void *func_139320(void *o, int idx);
extern int func_024D38(int offset, unsigned char mask);

int func_138630(void *o, int idx)
{
    void *value = func_139320(o, idx);
    return func_024D38((int)value, 0xff);
}
