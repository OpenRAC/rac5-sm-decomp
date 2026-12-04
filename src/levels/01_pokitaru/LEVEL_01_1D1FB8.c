/* LEVEL_01:0x1D1FB8 -- looks up the resource named by each of the two entries (0 when unnamed). */
extern struct GDE_Sound *func_12A068(unsigned int id);

typedef struct Entry {
    unsigned int id;
    int pad04[4];
    int handle;
} Entry;

typedef struct Owner {
    char pad00[0x6C];
    Entry entries[2];
} Owner;

void func_1D1FB8(Owner *object)
{
    int i;

    for (i = 0; i != 2; i++) {
        object->entries[i].handle = object->entries[i].id != 0 ? ((int)func_12A068(object->entries[i].id)) : 0;
    }
}
