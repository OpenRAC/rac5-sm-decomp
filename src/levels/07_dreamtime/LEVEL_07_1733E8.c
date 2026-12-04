extern void *func_01AA20(void);
struct TriggerVolume;
extern int func_086800(const struct TriggerVolume *volume, const float *point);

int func_1733E8(char *record)
{
    char *nested = *(char **)(record + 0x54);
    void *value = func_01AA20();
    return func_086800((const struct TriggerVolume *)(*(int *)(nested + 0x34)), (const float *)value) != 0;
}
