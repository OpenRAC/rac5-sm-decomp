/* RAC5 role
 * Symbol: func_1600A0
 * Name: CreateObjectReplacingOldest
 * Kind: inferred
 * Subsystem: Objects / Creation
 * Confidence: medium
 * Behavior: Returns null when func_1638F0 reports the position 0x30 bytes
 *   into the given object as taken. Otherwise it creates an object from the
 *   class entry with key 0xC53C70CE through func_06F830. When that fails, it
 *   searches the class's object array for the active object with the largest
 *   value at 0x70, shuts that one down with func_06F940 and func_06FA20, and
 *   tries once more. It returns the new object or null.
 * Evidence: func_06F830 is the accepted create call that takes a class
 *   entry, a key and an origin, and func_06F940 clears the active flag. That
 *   the value at 0x70 is an age is inferred from this use.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1600A0; one complete USA placement
 */

/* LEVEL_16.REL:0x1600A0 */
typedef struct {
    char pad00[0x64];
    unsigned int flags;
    char pad68[8];
    float age;
    char pad74[0x80 - 0x74];
} Object;

typedef struct {
    char pad00[0xC];
    Object *objects;
    char pad10[0x24 - 0x10];
    unsigned int key;
    char pad28[0x30 - 0x28];
    int count;
    char pad34[0x44 - 0x34];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

extern Table *D_001B48A0;

extern int func_1638F0(void *pos);
extern Object *func_06F830(Entry *entry, unsigned int key, void *origin, int a);
extern void func_06F940(Object *o, int notify);
extern void func_06FA20(Object *o);

static __inline__ Entry *FindEntry(Table *table, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].key == key)
            return &table->entries[i];
    }
    return 0;
}

static __inline__ Object *Create(void *origin)
{
    Entry *entry = FindEntry(D_001B48A0, 0xC53C70CE);

    if (entry == 0)
        return 0;
    return func_06F830(entry, 0x50897E6E, origin, 0xFF);
}

static __inline__ Object *FindOldest(Entry *entry)
{
    Object *o;
    Object *end;
    Object *oldest;
    float age;

    o = entry->objects;
    end = o + entry->count;
    oldest = 0;
    age = 0.0f;
    for (; o != end; o++) {
        if ((o->flags & 7) == 1 && o->age > age) {
            age = o->age;
            oldest = o;
        }
    }
    return oldest;
}

Object *func_1600A0(char *origin)
{
    Object *o;
    Object *old;

    if (func_1638F0(origin + 0x30) != 0)
        return 0;
    o = Create(origin);
    if (o == 0) {
        old = FindOldest(FindEntry(D_001B48A0, 0xC53C70CE));
        if (old != 0) {
            func_06F940(old, 1);
            if (old->flags & 6)
                func_06FA20(old);
        }
        o = Create(origin);
    }
    return o;
}
