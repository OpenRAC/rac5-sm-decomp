extern void func_070018(void *, float *, int);

void func_188FE8(char *record, void *moby)
{
    func_070018(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_070018(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
