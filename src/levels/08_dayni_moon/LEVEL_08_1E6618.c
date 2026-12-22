/* RAC5 role
 * Symbol: func_1E6618
 * Name: CreateParticleEmitter
 * Kind: inferred
 * Subsystem: Effects / Object creation
 * Confidence: medium
 * Behavior: Finds the class entry whose key is 0x4AC0D376 in the table at
 *   D_0024FC50, creates an object from it with func_0844E0 and the default
 *   transform D_00261A40, and fills it with func_1E6740 from the caller's
 *   owner, position, four numbers and flag. It returns the new object, or null
 *   when the class entry or the object is missing.
 * Evidence: func_1E6740 copies three floats from the position argument to
 *   the object, fills several records with random values and stores the owner
 *   only when the last argument is set. The meaning of the four numbers is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1E6618; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1E6618 */
typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x44 - 0x28];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct Object Object;

extern Table *D_0024FC50;
extern char D_00261A40[];

extern Object *func_0844E0(Entry *entry, int a, void *origin, int c);
extern void func_1E6740(Object *o, int owner, float *pos, float f0, float f1, float f2, float f3, int keepOwner);

static __inline__ Entry *FindEntry(Table *table, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].key == key)
            return &table->entries[i];
    }
    return 0;
}

static __inline__ Object *CreateObject(unsigned int key, void *origin)
{
    Entry *entry = FindEntry(D_0024FC50, key);

    if (entry == 0)
        return 0;
    return func_0844E0(entry, 0, origin, 0xFF);
}

Object *func_1E6618(int owner, float *pos, float f0, float f1, float f2, float f3, int keepOwner)
{
    Object *o = CreateObject(0x4AC0D376, D_00261A40);

    if (o == 0)
        return 0;
    func_1E6740(o, owner, pos, f0, f1, f2, f3, keepOwner);
    return o;
}
