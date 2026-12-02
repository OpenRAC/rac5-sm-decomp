extern void func_079B18(void *, float *, int);

void func_1B7F80(char *record, void *moby)
{
    func_079B18(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_079B18(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
