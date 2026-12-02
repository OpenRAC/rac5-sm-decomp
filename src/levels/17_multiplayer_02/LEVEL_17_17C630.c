extern void func_070748(void *, float *, int);

void func_17C630(char *record, void *moby)
{
    func_070748(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_070748(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
