/* RAC5 role
 * Symbol: func_1CCF00
 * Name: RefreshGridEntryFlags
 * Kind: descriptive
 * Subsystem: Collision / Object grid
 * Confidence: high
 * Behavior: Rebuilds the flag half-word of an object in the collision grid.
 *   It does nothing unless bit 0x20 of the object flags is set; then it clears
 *   that bit, keeps bits 0x1400, adds bits for the three shape pointers of the
 *   object part, for category 1 and for flag bit 3, and stores the result at
 *   +8 of the grid entry named by the object handle. A handle slot of 0xFFFF
 *   means that there is no entry, and nothing is stored.
 * Evidence: The entry is found through the grid table D_0024A578 by the grid
 *   number and slot of the handle, as in LEVEL_01_1CBEF0, which marks the same
 *   half-word busy during a probe. LEVEL_01_1B7AC0 contains the same rebuild
 *   before it moves the camera. The names of the single flag bits are not
 *   known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1CCF00; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1CCF00 */
typedef struct {
    char pad_00[0xC];
    int shape_0C;
    int shape_10;
    int shape_14;
    char pad_18[0x34 - 0x18];
} PartInfo;

typedef struct {
    char pad_00[4];
    PartInfo *parts;
    char pad_08[0x3F - 0x8];
    unsigned char category;
} Kind;

typedef struct {
    unsigned short slot;
    unsigned char pad_02;
    unsigned char grid;
} Handle;

typedef struct {
    char pad_00[8];
    unsigned short flags;
    char pad_0A[0x10 - 0xA];
} Entry;

typedef struct {
    char pad_00[0x64];
    Entry *entries;
} Grid;

typedef struct {
    char pad_00[0x40];
    Kind *kind;
    unsigned char part;
    char pad_45[0x58 - 0x45];
    Handle *handle;
    char pad_5C[0x64 - 0x5C];
    int flags;
} Object;

extern Grid D_0024A578[];

static __inline__ void SetEntryFlags(Handle *handle, unsigned int flags)
{
    if (handle->slot != 0xFFFF) {
        Entry *entry = D_0024A578[handle->grid].entries + handle->slot;

        entry->flags = flags;
    }
}

void func_1CCF00(Object *object)
{
    int flags = object->flags;
    unsigned int kept;
    unsigned int plain;
    unsigned int result;
    PartInfo *info;

    if (flags & 0x20) {
        object->flags = flags & ~0x20;
        info = &object->kind->parts[object->part];
        kept = flags & 0x1400;
        plain = kept | 1;
        result = kept | 0x81;
        if (info->shape_0C == 0)
            result = plain;
        if (info->shape_10 != 0)
            result |= 0x100;
        if (info->shape_14 != 0)
            result |= 0x200;
        if (object->kind->category == 1)
            result |= 0x800;
        if (((unsigned int)object->flags >> 3) & 1)
            result |= 0x400;
        SetEntryFlags(object->handle, result);
    }
}
