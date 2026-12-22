/* RAC5 role
 * Symbol: func_19AE28
 * Name: Lvl07Help_Activate
 * Kind: descriptive
 * Subsystem: Level scripts / Dreamtime help
 * Confidence: high
 * Behavior: Rebases six stored resource offsets in order and returns 0 at
 *   the first one that is missing, or not loaded for three of them. It then
 *   searches the template table for hash 0xD057AC67 and keeps the entry (or
 *   null) in D_0021D05C, clears 24 bytes of the object record, sets bit 2 of
 *   its first word when progress bit 2 of byte 0x32 is set, and returns 1.
 * Evidence: The body is the activate slot of Lvl07Help. func_027810 is the
 *   accepted progress bit test, and offsets are rebased with D_0021B094 as in
 *   the other activation routines of the level. The template and the record
 *   fields are not identified.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19AE28; one complete USA placement
 */

/* LEVEL_07.REL:0x19AE28 */
typedef struct {
    int offset[8];
} Resources;

typedef struct {
    char pad_00[0x54];
    Resources *resources;
    unsigned int *record;
} Obj;

typedef struct {
    char pad_00[0x24];
    unsigned int hash;
    char pad_28[0x1C];
} Template;

typedef struct {
    char pad_00[0x34];
    Template *entries;
    unsigned int count;
} TemplateTable;

typedef struct {
    char pad_00[0x40];
    int loaded;
} Resource;

extern int D_0021B094;
extern TemplateTable *D_0021B090;
extern Template *D_0021D05C;

extern void *memset(void *p, int c, unsigned int n);
extern unsigned int func_027810(int index, unsigned int bit);

static __inline__ int Rebase(int *slot)
{
    int offset = *slot;

    if (offset == 0) {
        return 0;
    }
    *slot = D_0021B094 + offset;
    return 1;
}

static __inline__ int RebaseLoaded(int *slot)
{
    int offset = *slot;
    Resource *resource;

    if (offset == 0) {
        return 0;
    }
    resource = (Resource *)(D_0021B094 + offset);
    if (resource->loaded == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (int)resource;
    return 1;
}

static __inline__ Template *FindTemplate(TemplateTable *table, unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].hash == hash) {
            return &table->entries[i];
        }
    }
    return 0;
}

int func_19AE28(Obj *obj)
{
    Resources *resources = obj->resources;
    unsigned int *record = obj->record;

    if (!Rebase(&resources->offset[0])) {
        return 0;
    }
    if (!RebaseLoaded(&resources->offset[1])) {
        return 0;
    }
    if (!RebaseLoaded(&resources->offset[4])) {
        return 0;
    }
    if (!RebaseLoaded(&resources->offset[5])) {
        return 0;
    }
    if (!Rebase(&resources->offset[6])) {
        return 0;
    }
    if (!Rebase(&resources->offset[7])) {
        return 0;
    }
    D_0021D05C = FindTemplate(D_0021B090, 0xD057AC67);
    memset(record, 0, 0x18);
    if (func_027810(0x32, 2) != 0) {
        *record |= 4;
    }
    return 1;
}
