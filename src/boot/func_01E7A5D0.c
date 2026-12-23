/* RAC5 role
 * Symbol: func_01E7A5D0
 * Name: RegisterParticleSystemSlot
 * Kind: descriptive
 * Subsystem: Particles / System table
 * Confidence: high
 * Behavior: Claims a slot in the table of 32 particle systems for a
 *   description and returns its index. When the table is full it returns -1,
 *   or with the second argument set it reuses the last system that is marked
 *   as reusable and has no groups. It copies the description, stores the
 *   texture size and the number of units per 4096 byte block, empties the
 *   group list, asks for a new sort, and lists systems that have a destroy
 *   function.
 * Evidence: PAR_RegisterSystem__FPC10PAR_System calls it for a description
 *   that is not in the table yet. DRAW_GetTextureSize__FPiT0i gives the size,
 *   and func_1E7A3E0 sorts the same table D_01F695A8. The purpose of the list
 *   of systems with a destroy function is not known.
 * Scope: SCUS_976.15, BOOT 0x01E7A5D0, one placement
 */

/* USA boot 0x01E7A5D0, 408 bytes. */
typedef struct PAR_Group {
    struct PAR_Group *units_previous;
    struct PAR_Group *units_next;
    struct PAR_Group *next;
    struct PAR_Group *previous;
    unsigned short index;
    unsigned char block_mode;
    unsigned char last_unit;
} PAR_Group;

typedef struct {
    unsigned short flags;
    unsigned short texture;
    void *update;
    unsigned short unit_size;
    unsigned char mode;
    unsigned char vertices_per_primitive;
    void *destroy;
} PAR_System;

typedef struct {
    PAR_System system;
    PAR_Group head;
    unsigned short width;
    unsigned short height;
} PAR_Entry;

typedef struct {
    char pad000[0x3C];
    PAR_Entry entries[32];
    int count;
    unsigned short order[32];
    unsigned short destroyed[32];
    int destroyed_count;
    int sort_depth;
    char locked;
    unsigned char unsorted;
} PAR_State;

extern PAR_State D_01F695A8;
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);

static __inline__ long IsEmpty(const PAR_Entry *entry)
{
    long empty = 0;
    const PAR_Group *previous = entry->head.previous;

    if (previous == &entry->head) {
        int alone = previous->units_next == previous;

        empty = alone;
    }
    return empty;
}

int func_01E7A5D0(const PAR_System *system, int reuse)
{
    int index = D_01F695A8.count;
    int units = 0x1000 / system->unit_size;
    PAR_Entry *entry = &D_01F695A8.entries[index];
    int width;
    int height;

    if (index >= 32) {
        PAR_Entry *candidate;

        if (reuse) {
            for (candidate = entry - 1;; candidate--) {
                if (candidate == D_01F695A8.entries)
                    return -1;
                if ((candidate->system.mode & 1) && (IsEmpty(candidate) & 0xFF))
                    break;
            }
            entry = candidate;
            index = entry - D_01F695A8.entries;
        } else {
            return -1;
        }
    } else {
        D_01F695A8.count = index + 1;
    }
    DRAW_GetTextureSize__FPiT0i(&width, &height, system->texture & 0x7FF);
    entry->system = *system;
    entry->width = width;
    entry->height = height;
    entry->head.next = &entry->head;
    entry->head.previous = &entry->head;
    entry->head.index = index;
    entry->head.last_unit = units - 1;
    entry->head.block_mode = 0;
    entry->head.units_next = &entry->head;
    entry->head.units_previous = &entry->head;
    D_01F695A8.unsorted = 1;
    if (system->destroy) {
        D_01F695A8.destroyed[D_01F695A8.destroyed_count] = index;
        D_01F695A8.destroyed_count++;
    }
    return index;
}
