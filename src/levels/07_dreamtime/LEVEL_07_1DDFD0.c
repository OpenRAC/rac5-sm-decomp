extern void func_07F200(void *, float *, int);

void func_1DDFD0(char *record, void *moby)
{
    func_07F200(moby, (float *)(record + 0x3c), *(int *)(record + 0x60));
    func_07F200(moby, (float *)(record + 0x48), *(int *)(record + 100));
}
