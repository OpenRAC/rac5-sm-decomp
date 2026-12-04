/* LEVEL_03:0x1E3FB8 -- placement copy of LEVEL_01_1D1FB8.c: looks up the resource named by each of the two entries (0 when unnamed). */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *func_1282D0(unsigned int signature);

typedef struct Entry {
    unsigned int id;
    int pad04[4];
    GDE_Sound *handle;
} Entry;

typedef struct Owner {
    char pad00[0x6C];
    Entry entries[2];
} Owner;

void func_1E3FB8(Owner *object)
{
    int i;

    for (i = 0; i != 2; i++) {
        object->entries[i].handle = object->entries[i].id != 0 ? func_1282D0(object->entries[i].id) : 0;
    }
}
