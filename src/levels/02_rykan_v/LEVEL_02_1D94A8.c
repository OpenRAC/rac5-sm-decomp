/* Select the first entry with kind type 3 when activating the manager. */
typedef struct Kind {
    char pad0[0x3F];
    unsigned char type;
} Kind;

typedef struct Entry {
    char pad0[0x40];
    Kind *kind;
    char pad44[0x80 - 0x44];
} Entry;

typedef struct Pool {
    char pad0[0x44];
    Entry *entries;
    unsigned int count;
} Pool;

typedef struct Obj {
    char pad0[0x54];
    Entry **out;
} Obj;

extern Pool *D_0021BD50;

int func_1D94A8(Obj *o)
{
    Entry **out = o->out;
    unsigned int i;

    for (i = 0; i < D_0021BD50->count; ++i) {
        Entry *entry = &D_0021BD50->entries[i];
        Kind *kind = entry->kind;
        if (kind != 0 && kind->type != 3)
            continue;
        if (kind != 0) {
            *out = entry;
            break;
        }
    }
    return 1;
}
