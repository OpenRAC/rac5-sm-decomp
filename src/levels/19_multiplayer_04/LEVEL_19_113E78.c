extern void *func_113490(int index);
extern int D_001B93F0[];

int func_113E78(int index)
{
    char *record = func_113490(index);
    return D_001B93F0[*(int *)(record + 0xfc8) + 1];
}
