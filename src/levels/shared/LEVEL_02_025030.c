typedef struct {
    char pad_00[0x10];
    void *stats[8];
    char pad_30[0x28];
} GadgetRecord;

typedef struct { GadgetRecord rows[1]; } Table;

extern Table D_00208258[];

void *func_025030(int slot, int entry, int table)
{
    int group = (int)((unsigned int)table + 1U);

    if ((unsigned int)slot < 25U && group >= 0 && group < 2) {
        return D_00208258[slot].rows[group].stats[entry];
    }
    return 0;
}
