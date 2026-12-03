extern void *func_0E5858(int index);
extern int D_0011A920[];

int func_0E6208(int index)
{
    char *record = func_0E5858(index);
    return D_0011A920[*(int *)(record + 0xfc8)];
}
