/* LEVEL_17:0x14EDD0 -- finds the record with the wanted key word (+0x24) in the global table (0x44-byte records, count at +0x38), publishes its base value and base plus index scaled by 0x80 when found, builds a packed handle from the shared halfword, starts the helper with it and stores the results of two lookups of fixed ids. */
typedef struct {
    char pad_00[0x0C];
    int base_0C;
    char pad_10[0x14];
    unsigned int key_24;
    char pad_28[0x1C];
} Record;

typedef struct {
    char pad_00[0x34];
    Record *records_34;
    unsigned int count_38;
} Table;

typedef struct {
    char pad_00[0x144];
    unsigned int w144;
} Shared;

extern Table *D_001A7EA0;
extern int D_001B11A4;
extern int D_001B11A8;
extern int D_001B11AC;
extern int D_001B11B0;
extern int D_002D63BC;
extern Shared D_0023F540;

extern void func_0D40E0(unsigned int value);
extern void func_0D99D0(int a);
extern struct GDE_Sound *func_106410(unsigned int value);

static __inline__ Record *Find(Table *t, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < t->count_38; i++) {
        if (t->records_34[i].key_24 == key) {
            return &t->records_34[i];
        }
    }
    return 0;
}

void func_14EDD0(void)
{
    Record *rec;

    rec = Find(D_001A7EA0, 0x9F6FE64BU);
    if (rec != 0) {
        D_001B11A4 = rec->base_0C;
        D_001B11A8 = D_001B11A4 + *(int *)((char *)rec + 0x30) * 0x80;
    }
    D_002D63BC = ((int (*)(unsigned int))func_0D40E0)((D_0023F540.w144 << 16) | 0x80007041U);
    func_0D99D0(0);
    D_001B11AC = ((int)func_106410(0x8A78A639U));
    D_001B11B0 = ((int)func_106410(0xA3660141U));
}
