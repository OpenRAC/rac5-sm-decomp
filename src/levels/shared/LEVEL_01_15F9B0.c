/* LEVEL_01:0x15F9B0 -- finds the record with key 0x03EB6DAE, prepares a local colour block, and for each of the record's items whose id appears in the 20-entry id table sets up the matching slot of the group with a facing request; then resets the list and attaches the 20 slots to the group. */
typedef struct S24 {
    float f[6];
} S24;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct G {
    char pad00[0xE4];
} G;

typedef struct Item {
    char pad00[4];
    int xa;
    char pad08[0x20 - 0x08];
    int id;
    char pad24[0x34 - 0x24];
} Item;

typedef struct Record {
    char pad00[4];
    Item *items;
    char pad08[0x24 - 0x08];
    int hash;
    char pad28[0x3C - 0x28];
    unsigned char count;
    char pad3D[0x44 - 0x3D];
} Record;

typedef struct Table {
    char pad00[0x34];
    Record *records;
    unsigned count;
} Table;

extern Table *D_00206D90;
extern const int D_0021F748[20];
extern int D_0021F848[];
extern Vec3 D_00217E58;
extern char D_00393B88[];
typedef struct Group {
    char head[0x34];
    G slots[20];
} Group;

extern Group D_00393C08;

extern void func_034098(char *object, unsigned int first, unsigned int second, int state);
extern void func_0363A0(G *g, S24 *s, int xa, int idx, Vec3 *to, Vec3 *from, float f);
extern void func_036380(char *item);
extern void func_0365D0(char *record, void *context, unsigned int first,
                        unsigned int second, unsigned int third);

static __inline__ Record *FindRecord(Table *t, int hash)
{
    unsigned i;

    for (i = 0; i < t->count; i++) {
        if (t->records[i].hash == hash)
            return &t->records[i];
    }
    return 0;
}

void func_15F9B0(void)
{
    S24 s;
    Record *rec;
    Item *it;
    Item *end;

    rec = FindRecord(D_00206D90, 0x03EB6DAE);
    func_034098((char *)&s, 0xFFFFFFFF, 0xFFFFFFFF, 1);
    it = rec->items;
    end = it + rec->count;
    for (; it != end; it++) {
        int id = it->id;
        int j;

        for (j = 0; j != 20; j++) {
            if (id == D_0021F748[j])
                break;
        }
        if (j != 20)
            func_0363A0(&D_00393C08.slots[j], &s, it->xa, -1, &D_00217E58, &D_00217E58, 0.15f);
    }
    func_036380(D_00393B88);
    func_0365D0((char *)&D_00393C08, D_00393B88, (unsigned int)D_00393C08.slots, 20, (unsigned int)D_0021F848);
}
