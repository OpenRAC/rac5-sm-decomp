extern void *func_0198F0(void);
struct TriggerVolume;
extern int func_082088(const struct TriggerVolume *volume, const float *point);

void func_16BD30(char *record)
{
    char *nested = *(char **)(record + 0x54);
    void *result = func_0198F0();
    func_082088((const struct TriggerVolume *)(*(void **)(nested + 0x10)), result);
}
