/* RAC5 role
 * Symbol: func_18A648
 * Name: DeactivateNanoBot
 * Kind: descriptive
 * Subsystem: NanoBot / Lifecycle
 * Confidence: high
 * Behavior: Releases what a NanoBot holds when it is deactivated. It clears
 *   the cell reserved in the block of its parent table and lowers the block
 *   count when the cell was in use, destroys each remaining particle unit,
 *   returns its pool entry and runs func_018998. The stored handles are
 *   cleared as they are released.
 * Evidence: The body is the deactivate callback of NanoBot. func_0940F0 is
 *   the body named PAR_UnitDestroy and func_091FB0 releases an index from one
 *   of the 0x68-byte pools at D_00216E78. The purpose of the special unit kept
 *   in D_001E0198 is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x18A648; one complete USA placement
 */

/* LEVEL_09.REL:0x18A648 */
typedef struct { char pad68[0x68]; } Pool;

typedef struct {
    char pad00[0x158];
    unsigned char count;
} Block;

typedef struct {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
} Cell;

typedef struct {
    char pad00[0x58];
    Block *block;
} Table;

typedef struct {
    char pad00[0x2C];
    Table *table_2C;
    char pad30[0x64 - 0x30];
    unsigned char cell_64;
    char pad65[2];
    unsigned char has_67;
} Rec;

typedef struct {
    unsigned short handle;
    char pad02;
    unsigned char pool;
    char pad04[0x28 - 4];
    int *handles[1];
} Slot;

typedef struct {
    char pad00[0x54];
    Rec *rec;
    Slot *slot;
} Obj;

extern Pool D_00216E78[];
extern const unsigned int D_0020D87C;
extern int *D_001E0198;
extern void func_091FB0(Pool *p, unsigned int index);
extern void func_0940F0(int *address);
extern void func_018998(Obj *o);
extern void *memset(void *p, int c, unsigned n);

static __inline__ void Release(Pool *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        func_091FB0(pool, *h);
        *h = 0xFFFF;
    }
}

void func_18A648(Obj *o)
{
    Rec *rec = o->rec;
    Slot *slot = o->slot;
    Block *block;
    Cell *cell;
    unsigned int i;

    if (rec->cell_64 != 0xFF) {
        block = rec->table_2C->block;
        cell = (Cell *)((char *)block + rec->cell_64 * 0x1C);
        if (cell->flags & 1) {
            block->count--;
        }
        memset(cell, 0, 0x1C);
    }
    if (rec->has_67 != 0) {
        for (i = 0; i < D_0020D87C; i++) {
            if (slot->handles[i] != 0) {
                if (slot->handles[i] == D_001E0198)
                    D_001E0198 = 0;
                else
                    func_0940F0(slot->handles[i]);
                slot->handles[i] = 0;
            }
        }
    }
    Release(&D_00216E78[slot->pool], &slot->handle);
    func_018998(o);
}
