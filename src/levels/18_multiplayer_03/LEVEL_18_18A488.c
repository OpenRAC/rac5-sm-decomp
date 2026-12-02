extern void func_06F6C8(void *, float *, int);

void func_18A488(char *record, void *moby)
{
    func_06F6C8(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_06F6C8(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
