/* RAC5 role
 * Symbol: func_1AE3A8
 * Name: CreateLightweightSystem
 * Kind: descriptive
 * Subsystem: Objects / Creation
 * Confidence: high
 * Behavior: Looks for the class with id 0x8AA8E3A3 in the level's class
 *   table. When it exists, one object of that class is created with key 0, no
 *   matrix and full alpha. In every case it then calls func_20F610. Returns
 *   nothing.
 * Evidence: The class table names 0x8AA8E3A3 LightweightSystem, and
 *   func_0844E0 is the object creation helper that receives a class entry, a
 *   key, a matrix and an alpha value. The only caller found, the activate
 *   callback at LEVEL_08:0x16EFC0, runs this function during set-up.
 *   func_20F610 clears the entries of a level table; their meaning is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1AE3A8; one complete USA placement
 */

/* LEVEL_08.REL:0x1AE3A8 */
typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Table *D_0024FC50;
extern Obj *func_0844E0(Entry *entry, unsigned int key, Matrix *m, int flags);
extern void func_20F610(void);

static __inline__ Entry *FindEntry(Table *table, unsigned int id)
{
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        Entry *entry = &table->entries[i];
        if (entry->id == id)
            return entry;
    }
    return 0;
}

static __inline__ Obj *CreateById(unsigned int id, unsigned int key, Matrix *m, int flags)
{
    Entry *entry = FindEntry(D_0024FC50, id);
    Obj *object;

    if (entry == 0)
        object = 0;
    else
        object = func_0844E0(entry, key, m, flags);
    return object;
}

void func_1AE3A8(void)
{
    CreateById(0x8AA8E3A3u, 0, 0, 255);
    func_20F610();
}
