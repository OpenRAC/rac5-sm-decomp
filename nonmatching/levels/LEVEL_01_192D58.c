/*
 * USA LEVEL_01.REL:0x192D58, pinned -O2 -G0.
 * 264/280 linked bytes, 69 differing words,
 * first difference at +0x0.
 * Reopen when evidence can identify the registry and owner layouts
 * independently of the inlined guard sequence.
 */

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
} ObjectType;

typedef struct {
    char pad00[0x10];
    ObjectType *type;
    char pad14[0xC];
    void *entries;
    unsigned int key;
    char pad28[0x17];
    unsigned char kind;
} ObjectInfo;

typedef struct {
    char pad00[0x40];
    ObjectInfo *info;
    char pad44[4];
    void *active;
    char pad4C[0x18];
    unsigned int flags;
} Object;

typedef struct {
    char pad00[0x28];
    Object *object;
} OwnerLink;

typedef struct {
    char pad00[0x58];
    OwnerLink *link;
    char pad5C[0x24];
} RegistryEntry;

extern RegistryEntry *D_00208774;
extern RegistryEntry *D_00208778;

int func_192D58(Object *object)
{
    ObjectInfo *info;
    RegistryEntry *entry;
    RegistryEntry *end;
    unsigned int flags;
    unsigned int key;

    if (object == 0)
        return 0;
    info = object->info;
    if (info->type->flags & 2)
        return 0;
    if (object->active == 0)
        return 0;
    flags = object->flags;
    if (flags & 0x4000)
        return 0;
    if (info->kind != 1 && info->key != 0x30D4C2E5U)
        return 0;

    key = info->key;
    if (key == 0x6DE6BC38U || key == 0xB132D54AU ||
        key == 0x131380ACU || key == 0xB9CDB17CU ||
        key == 0xEB86864BU || (flags & 8) != 0 ||
        info->entries == 0 || (flags & 0x4000) != 0)
        return 0;

    end = D_00208778;
    for (entry = D_00208774; entry != end; entry++) {
        if (entry->link->object == object)
            return 0;
    }
    return 1;
}
