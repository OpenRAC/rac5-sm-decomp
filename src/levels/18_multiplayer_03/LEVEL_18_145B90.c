/* Update the selected draw entry for each flagged ElectroSoldierMP group record. */
typedef struct RenderObject RenderObject;

typedef struct RecordLink {
    char pad00[0x2C];
    RenderObject *object;
} RecordLink;

typedef struct RecordInfo {
    char pad00[0x44];
    unsigned char entryIndex;
} RecordInfo;

typedef struct Record {
    char pad00[0x54];
    RecordLink *link;
    RecordInfo *info;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
    char pad68[0x80 - 0x68];
} Record;

typedef struct RecordGroup {
    char pad00[0xC];
    Record *records;
    char pad10[0x30 - 0x10];
    int count;
} RecordGroup;

extern void func_149790(RenderObject *object, int entryIndex);

void func_145B90(RecordGroup *group)
{
    Record *record = group->records;
    Record *end = record + group->count;

    for (; record != end; record++) {
        if (record->flags & 1)
            func_149790(record->link->object, record->info->entryIndex);
    }
}
