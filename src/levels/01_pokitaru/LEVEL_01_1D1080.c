extern void func_07D098(void *, float *, int);

void func_1D1080(char *record, void *moby)
{
    func_07D098(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_07D098(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
