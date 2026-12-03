extern void *func_112CE8(int index);
extern int D_001B8270[];

int func_113698(int index)
{
    char *record = func_112CE8(index);
    return D_001B8270[*(int *)(record + 0xfc8)];
}
