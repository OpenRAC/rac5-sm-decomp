extern void *func_111AA0(int index);
extern int D_001B96F0[];

int func_112488(int index)
{
    char *record = func_111AA0(index);
    return D_001B96F0[*(int *)(record + 0xfc8) + 1];
}
