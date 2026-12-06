typedef struct {
    unsigned char unknown00[0x40];
    unsigned int available;
} LinkedRecord;

typedef struct {
    unsigned int entry0, entry4, entry8, entryC, entry10;
} OffsetRecord;

typedef struct {
    char unknown00[0x54];
    OffsetRecord *offsets;
} Object;

extern unsigned int D_0020F9F4;

static __inline__ void rebase_checked(unsigned int *field)
{
    unsigned int offset = *field;
    if (offset != 0) {
        unsigned int address = D_0020F9F4 + offset;
        if (((LinkedRecord *)address)->available == 0)
            *field = 0;
        else
            *field = address;
    }
}

void func_1C7D30(Object *o)
{
    OffsetRecord *record = o->offsets;
    rebase_checked(&record->entry0);
    if (record->entry4 != 0)
        record->entry4 = D_0020F9F4 + record->entry4;
    rebase_checked(&record->entryC);
    rebase_checked(&record->entry8);
    rebase_checked(&record->entry10);
}
