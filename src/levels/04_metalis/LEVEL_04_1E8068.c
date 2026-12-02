extern void func_0804F8(void *, float *, int);

void func_1E8068(char *record, void *moby)
{
    func_0804F8(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_0804F8(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
