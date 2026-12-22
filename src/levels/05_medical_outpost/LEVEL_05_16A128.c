/* RAC5 role
 * Symbol: func_16A128
 * Name: ReleaseSlotAndReset
 * Kind: inferred
 * Subsystem: Objects / Slot pool
 * Confidence: medium
 * Behavior: When the object's descriptor has a linked target, it frees the
 *   slot the object holds: a slot still in use is switched off through
 *   func_15FDA0, the used count of the table is lowered if the slot is still
 *   marked, and the 28-byte slot record is cleared. The slot number is then
 *   set to 0xFF, two object flags are cleared, the two key records of the
 *   object are detached, and func_162870 is told about the target and the
 *   stored byte argument before flag 8 is set. Without a target it only tears
 *   the object down with func_079CF8.
 * Evidence: func_15FDA0 clears bit 0 of the same slot flags and lowers the
 *   same count byte, and func_074060 releases the record found for the key.
 *   What the slots stand for and what flag 8 means are still unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x16A128; one complete USA placement
 */

/* LEVEL_05.REL:0x16A128 */
typedef struct {
    char pad0[0x18];
    unsigned char flags;
    char pad19[3];
} Slot;

typedef struct {
    Slot slots[12];
    char pad150[8];
    unsigned char active;
} SlotTable;

typedef struct {
    char pad0[0x58];
    SlotTable *table;
} Pool;

typedef struct {
    char pad0[0x2C];
    Pool *pool;
    char pad30[4];
    void *target;
} Desc;

typedef struct {
    char pad0[0xC];
    unsigned short flags;
    char pad0E[0x90 - 0x0E];
    unsigned char slot;
    char pad91[3];
    unsigned char arg;
} State;

typedef struct {
    char pad0[0x48];
    char *link;
    char pad4C[0x54 - 0x4C];
    Desc *desc;
    State *st;
    char pad5C[8];
    int flags;
} Obj;

extern void *memset(void *p, int c, unsigned int n);
extern void func_15FDA0(Pool *p, int index);
extern void func_073400(Obj *o);
extern void func_074060(Obj *o);
extern void func_162870(void *target, int slot);
extern void func_079CF8(Obj *o, int notify);

static __inline__ int Pool_IsActive(Pool *pool, int index)
{
    return pool->table->slots[index].flags & 1;
}

static __inline__ void Pool_Free(Pool *pool, int index)
{
    SlotTable *table = pool->table;
    Slot *slot = &table->slots[index];

    if (slot->flags & 1) {
        table->active--;
    }
    memset(slot, 0, sizeof(Slot));
}

void func_16A128(Obj *o)
{
    Desc *d = o->desc;
    State *s = o->st;

    if (d->target) {
        if (s->slot != 0xFF) {
            if (Pool_IsActive(d->pool, s->slot)) {
                func_15FDA0(d->pool, s->slot);
            }
            Pool_Free(d->pool, s->slot);
            s->slot = 0xFF;
            o->flags &= ~0x10;
            o->flags &= ~0x20;
        }
        func_073400(o);
        func_074060(o);
        *(int *)(o->link + 0xDC) = 0;
        func_162870(d->target, s->arg);
        s->flags |= 8;
    } else {
        func_079CF8(o, 1);
    }
}
