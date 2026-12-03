extern void *func_112478(int index);
extern int D_001AB870[];

int func_112E60(int index)
{
    char *record = func_112478(index);
    return D_001AB870[*(int *)(record + 0xfc8) + 1];
}
