/* LEVEL_06:0x17E108 -- turns the offsets in an object's link block into pointers from the shared base: four target entries and an extra entry must each be set and live (a dead one is cleared), the data block must be set; on success clears the object's state byte, sets its timer to 30 and returns 1, otherwise returns 0. */
typedef struct Entry {
    char pad00[0x40];
    int live;
} Entry;

typedef struct Links {
    Entry *target[4];
    char *data;
    Entry *extra;
} Links;

typedef struct Obj {
    char pad00[0x46];
    unsigned char state;
    char pad47[0x54 - 0x47];
    Links *links;
    char pad58[0x76 - 0x58];
    unsigned char timer;
} Obj;

extern char *D_001F5994;

static __inline__ int ResolveEntry(Entry **slot)
{
    Entry *e;

    if (*slot == 0)
        return 0;
    e = (Entry *)(D_001F5994 + (int)*slot);
    if (e->live == 0) {
        *slot = 0;
        return 0;
    }
    *slot = e;
    return 1;
}

static __inline__ int ResolveData(char **slot)
{
    if (*slot == 0)
        return 0;
    *slot = D_001F5994 + (int)*slot;
    return 1;
}

int func_17E108(Obj *self)
{
    Links *links = self->links;
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (!ResolveEntry(&links->target[i]))
            return 0;
    }
    if (!ResolveData(&links->data))
        return 0;
    if (!ResolveEntry(&links->extra))
        return 0;
    self->state = 0;
    self->timer = 30;
    return 1;
}
