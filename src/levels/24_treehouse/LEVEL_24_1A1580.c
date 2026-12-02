extern void func_077778(void *, float *, int);

void func_1A1580(char *record, void *moby)
{
    func_077778(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_077778(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
