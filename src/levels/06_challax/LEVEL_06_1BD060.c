extern void func_076C78(void *, float *, int);

void func_1BD060(char *record, void *moby)
{
    func_076C78(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_076C78(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
