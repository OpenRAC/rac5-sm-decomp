extern void func_07D6C8(void *, float *, int);

void func_1D5428(char *record, void *moby)
{
    func_07D6C8(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_07D6C8(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
