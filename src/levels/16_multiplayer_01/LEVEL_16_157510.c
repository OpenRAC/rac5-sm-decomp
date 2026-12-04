/* Update the selected draw entry for each flagged TMRobotTorsoB group record. */
typedef struct RenderObject RenderObject;

typedef struct RecordLink {
    RenderObject *object;
} RecordLink;

typedef struct RecordInfo {
    char pad00[0x6C];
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

extern void func_14B018(RenderObject *object, int entryIndex);

void func_157510(RecordGroup *group)
{
    Record *record = group->records;
    Record *end = record + group->count;

    for (; record != end; record++) {
        if (record->flags & 1)
            func_14B018(record->link->object, record->info->entryIndex);
    }
}
