struct TriggerVolume;
extern int func_076698(const struct TriggerVolume *volume, const float *point);

int func_15D328(unsigned char *record, void *key)
{
    if (record[0x45] == 0) {
        void **values = *(void ***)(record + 0x54);
        return func_076698((const struct TriggerVolume *)(values[0]), (const float *)key);
    }
    return 0;
}
