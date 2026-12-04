/* LEVEL_01.REL:0x018318, pinned / gnu-ee-trial.
 * Linked size is 1184 bytes. Retail size is 1208 bytes. The first differing word is at +0x4.
 * Recover register and alias lifetimes in the record construction and small bulk copies.
 */
typedef struct {
    unsigned char bytes[64];
} RawTransform;

typedef struct {
    RawTransform transform;
    char pad40[5];
    unsigned char field45;
    char pad46[0x54 - 0x46];
    const void *payload;
    char pad58[4];
    unsigned int field5C;
    char pad60[4];
    unsigned int field64;
    char pad68[0x80 - 0x68];
} SourceInstance;

typedef struct {
    RawTransform transform;
    void *payload;
    unsigned int field44;
    unsigned int field48;
    unsigned char field4C;
} Instance;

typedef struct {
    char pad00[0x0C];
    const SourceInstance *instances;
    char pad10[0x2C - 0x10];
    unsigned int payload_size;
    unsigned int count;
    char pad34[0x44 - 0x34];
} InstanceGroup;

typedef struct {
    RawTransform transform;
    unsigned int field40;
    unsigned char field44;
} Record48;

typedef struct {
    RawTransform transform;
    unsigned char field40;
    char pad41[3];
} Record44;

struct LevelHeader {
    char pad00[0x1C];
    const unsigned char *records44;
    unsigned int count44;
    char pad24[8];
    const unsigned char *records48;
    unsigned int count48;
    const InstanceGroup *groups;
    unsigned int group_count;
    char pad3C[0x48 - 0x3C];
    unsigned int instance_count;
};

struct LevelRuntime {
    Instance *instances;
    Record48 *records48;
    Record44 *records44;
    void *bits0;
    void *bits1;
};

extern struct LevelHeader *D_00206D90;
extern struct LevelRuntime *D_001EF3CC;
extern char D_0020BE18[];

extern void *func_10F7A0(int size, int type, char *file, int line);
extern void *memcpy(void *destination, const void *source, unsigned int size);
extern void *memset(void *destination, int value, unsigned int size);

#define ALIGN16(size) (((size) + 15) & ~15u)

int func_018318(void)
{
    struct LevelHeader *level;
    const InstanceGroup *group, *end_group;
    unsigned int payload_offset, records48_offset, records44_offset;
    unsigned int bitmap_size, bits0_offset, bits1_offset;
    unsigned char *storage;
    Instance *instance;
    const unsigned char *source;
    Record48 *record48, *end48;
    Record44 *record44, *end44;

    level = D_00206D90;
    group = level->groups;
    end_group = group + level->group_count;
    payload_offset = 0x20 + level->instance_count * sizeof(Instance);
    records48_offset = payload_offset;
    for (; group < end_group; ++group) {
        records48_offset += ALIGN16(group->count * group->payload_size);
    }

    level = D_00206D90;
    records44_offset = records48_offset + ALIGN16(level->count48 * sizeof(Record48));
    bits0_offset = records44_offset + ALIGN16(level->count44 * sizeof(Record44));
    bitmap_size = ((level->instance_count + 31) & ~31u) >> 3;
    bits1_offset = bits0_offset + ALIGN16(bitmap_size);
    storage = func_10F7A0(bits1_offset + ALIGN16(bitmap_size), 15, D_0020BE18, 0x5F0);
    if (!storage)
        return 0;

    D_001EF3CC = (struct LevelRuntime *)storage;
    D_001EF3CC->instances = (Instance *)(storage + 0x20);
    D_001EF3CC->records48 = (Record48 *)(storage + records48_offset);
    D_001EF3CC->records44 = (Record44 *)(storage + records44_offset);
    D_001EF3CC->bits0 = storage + bits0_offset;
    D_001EF3CC->bits1 = storage + bits1_offset;

    level = D_00206D90;
    group = level->groups;
    end_group = group + level->group_count;
    instance = D_001EF3CC->instances;
    for (; group < end_group; ++group) {
        const SourceInstance *entry = group->instances;
        const SourceInstance *end = entry + group->count;

        for (; entry < end; ++entry, ++instance) {
            instance->transform = entry->transform;
            instance->field44 = entry->field5C;
            instance->field48 = entry->field64;
            instance->field4C = entry->field45;
            if (entry->payload) {
                instance->payload = storage + payload_offset;
                memcpy(instance->payload, entry->payload, group->payload_size);
                payload_offset += group->payload_size;
            } else {
                instance->payload = 0;
            }
        }
        payload_offset = ALIGN16(payload_offset);
    }

    level = D_00206D90;
    source = level->records48;
    record48 = D_001EF3CC->records48;
    end48 = record48 + level->count48;
    for (; record48 < end48; ++record48) {
        record48->transform = *(const RawTransform *)source;
        record48->field40 = *(const unsigned int *)(source + 0x5C);
        record48->field44 = source[0x61];
        source += 0x64 + source[0x62] * 8;
    }

    level = D_00206D90;
    source = level->records44;
    record44 = D_001EF3CC->records44;
    end44 = record44 + level->count44;
    for (; record44 < end44; ++record44) {
        record44->transform = *(const RawTransform *)source;
        record44->field40 = source[0x53];
        source += 0x54 + source[0x51] * 8;
    }

    memset(D_001EF3CC->bits0, 0, bitmap_size);
    memset(D_001EF3CC->bits1, 0, bitmap_size);
    return 1;
}
