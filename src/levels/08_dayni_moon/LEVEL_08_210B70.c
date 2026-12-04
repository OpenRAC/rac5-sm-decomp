extern void func_085008(void *, float *, int);

void func_210B70(char *record, void *moby)
{
    func_085008(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_085008(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
