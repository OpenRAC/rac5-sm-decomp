extern void *func_0198F0(void);
extern int func_082088(const void *volume, const float *point);

void func_16BD30(char *record)
{
    char *nested = *(char **)(record + 0x54);
    void *result = func_0198F0();
    func_082088(*(void **)(nested + 0x10), result);
}
