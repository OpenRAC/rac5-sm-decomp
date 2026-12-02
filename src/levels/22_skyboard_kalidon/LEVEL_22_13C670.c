extern void func_06FA70(void *, float *, int);

void func_13C670(char *record, void *moby)
{
    func_06FA70(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_06FA70(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
