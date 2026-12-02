extern void func_07CE78(void *, float *, int);

void func_1E1818(char *record, void *moby)
{
    func_07CE78(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_07CE78(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
