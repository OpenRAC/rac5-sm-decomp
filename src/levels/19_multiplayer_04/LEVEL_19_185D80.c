extern void func_070160(void *, float *, int);

void func_185D80(char *record, void *moby)
{
    func_070160(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_070160(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
