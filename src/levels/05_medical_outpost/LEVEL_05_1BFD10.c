extern void func_07A738(void *, float *, int);

void func_1BFD10(char *record, void *moby)
{
    func_07A738(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_07A738(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
