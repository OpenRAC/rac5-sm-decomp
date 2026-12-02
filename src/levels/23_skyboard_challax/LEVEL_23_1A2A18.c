extern void func_074498(void *, float *, int);

void func_1A2A18(char *record, void *moby)
{
    func_074498(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_074498(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
