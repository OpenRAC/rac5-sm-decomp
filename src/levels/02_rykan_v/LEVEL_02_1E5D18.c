extern void func_083968(void *, float *, int);

void func_1E5D18(char *record, void *moby)
{
    func_083968(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_083968(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
