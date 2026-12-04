/* USA LEVEL_16.REL 0x1130A8, 984 bytes.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link: 1008/984 bytes, 237 differing words, first at +0x38.
 * Reopen with the keyed spawn scan and the original pose and name-key stack layout.
 */

typedef struct Slot {
    unsigned char prefix[0xFC];
    int side;
} Slot;

typedef struct SavedSlot {
    unsigned char prefix[0x28];
    short kind;
    unsigned char tail[0x5CE];
} SavedSlot;

typedef struct SpawnEntry {
    unsigned char prefix[0x24];
    unsigned int signature;
    unsigned char tail[0x1C];
} SpawnEntry;

typedef struct SpawnedObject {
    unsigned char prefix[0x47];
    unsigned char configuration;
} SpawnedObject;

typedef struct ObjectGroup {
    unsigned char prefix[0x10];
    unsigned char *objects;
    unsigned int count;
} ObjectGroup;

typedef struct LevelData {
    unsigned char prefix[0x14];
    ObjectGroup *first;
    unsigned int first_count;
    unsigned char gap_1C[8];
    ObjectGroup *second;
    unsigned int second_count;
    unsigned char gap_2C[8];
    SpawnEntry *spawn_entries;
    unsigned int spawn_count;
} LevelData;

extern SavedSlot *D_001A1AB8;
extern LevelData *D_001B48A0;
extern unsigned char D_001B4C30, D_001B4C31;
extern int D_001B4C34, D_001B4C38, D_001B4C28, D_001B4C2C;
extern unsigned int D_001B4C48[];
extern unsigned char D_001B4C88[][2];
extern unsigned int D_001B8210[][3][2];
extern int D_001D04A0, D_001E7B74;
extern const int D_001CF668[2];
extern const char D_001CF670[];

extern Slot *func_112CE8(unsigned int index);
extern int func_112E48(void);
extern void func_114208(void *slot, float *pose);
extern int func_115268(int side, Slot *slot);
extern void func_116FC8(Slot *slot);
extern SpawnedObject *func_06F830(SpawnEntry *entry, unsigned int key,
                                 const void *pose, int flags);
extern void func_036710(void *slot, SpawnedObject *object, int active);
extern char *func_10F330(int key);
extern int func_116538(Slot *slot, const char *name);
extern unsigned int func_112E00(void);
extern void func_075B00(void *object);
extern void func_076328(void *object);
extern int sprintf(char *dst, const char *format, ...);

int func_1130A8(void)
{
    unsigned int index;
    float pose[16];
    char name[32];
    int name_keys[2];

    if (D_001B4C31) {
        return 0;
    }
    for (index = 0; index < 2; index++) {
        Slot *slot = func_112CE8(index);
        int side = func_112E48() ? D_001B4C38 & 1 : 0;
        short kind;
        SpawnEntry *entry = 0;
        SpawnedObject *object;
        LevelData *level;
        unsigned int i;
        unsigned int key;

        D_001B4C38++;
        kind = D_001A1AB8[index].kind;
        slot->side = side;
        func_114208(slot, pose);
        func_115268(slot->side, slot);
        func_116FC8(slot);
        level = D_001B48A0;
        key = D_001B4C48[kind];
        for (i = 0; i < level->spawn_count; i++) {
            if (level->spawn_entries[i].signature == 0xC7358C6B) {
                entry = &level->spawn_entries[i];
                break;
            }
        }
        object = entry ? func_06F830(entry, key, pose, 0xFF) : 0;
        if (object == 0) {
            return 0;
        }
        object->configuration = D_001B4C88[kind][side];
        func_036710(slot, object, 1);
        name_keys[0] = D_001CF668[0];
        name_keys[1] = D_001CF668[1];
        sprintf(name, D_001CF670, func_10F330(name_keys[index]));
        func_116538(slot, name);
    }

    D_001B4C30 = 1;
    D_001B4C31 = 1;
    D_001B4C34 = D_001E7B74 ? 2 : 1;
    if (func_112E00() == 0) {
        int level_index = D_001D04A0 - 16;
        ObjectGroup *group = D_001B48A0->first;
        ObjectGroup *limit = group + D_001B48A0->first_count;

        for (; group != limit; group++) {
            unsigned char *object = group->objects;
            unsigned int i;
            for (i = 0; i < group->count; i++) {
                unsigned int mask = D_001B8210[level_index][D_001B4C28][D_001B4C2C];
                if (mask & (1u << (object[0x52] & 31))) {
                    func_075B00(object);
                }
                object += 0x54 + 8 * object[0x51];
            }
        }
        group = D_001B48A0->second;
        limit = group + D_001B48A0->second_count;
        for (; group != limit; group++) {
            unsigned char *object = group->objects;
            unsigned int i;
            for (i = 0; i < group->count; i++) {
                unsigned int mask = D_001B8210[level_index][D_001B4C28][D_001B4C2C];
                if (mask & (1u << (object[0x60] & 31))) {
                    func_076328(object);
                }
                object += 0x64 + 8 * object[0x62];
            }
        }
    }
    return 1;
}
