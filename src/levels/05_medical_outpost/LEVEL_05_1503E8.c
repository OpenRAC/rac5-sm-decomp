/* RAC5 role
 * Symbol: func_1503E8
 * Name: InitBoltController
 * Kind: descriptive
 * Subsystem: Pickups / Bolt controller
 * Confidence: high
 * Behavior: Marks the controller D_0037DA58 active, stores three float
 *   parameters, sets up its item pool of 0x100 entries and its list link, and
 *   fills its sound tables. It then looks up the object with key 0x5B5510B3 in
 *   the level object table and, for every part whose key is one of the three
 *   in D_0020C1E0, sets up the matching model of the controller with
 *   func_031DC8. Finally it calls func_14F990.
 * Evidence: func_14CC38 belongs to the BoltController source folder,
 *   func_02D140 fills a pool header and func_09E0D0 initializes a link node.
 *   The object table is the global D_001F5E10 with a stride of 0x44 per object
 *   and 0x34 per part. The meaning of the three stored floats is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1503E8; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1503E8 */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Part {
    char pad00[4];
    const u8 *model;
    char pad08[0x18];
    u32 key;
    char pad24[0x10];
} Part;

typedef struct Object {
    char pad00[4];
    Part *parts;
    char pad08[0x1C];
    u32 key;
    char pad28[0x14];
    u8 part_count;
    char pad3D[7];
} Object;

typedef struct ObjectTable {
    char pad00[0x34];
    Object *objects;
    u32 count;
} ObjectTable;

typedef struct Tbl Tbl;
struct Link;

typedef struct Controller {
    char pad000[0x14];
    u32 models[3][44];
    char link[0x1C];
    int active;
    char pool[0x2C];
    char items[0x218];
    float f488;
    float f48C;
    float f490;
} Controller;

extern Controller D_0037DA58;
extern const u32 D_0020C1E0[3];
extern char D_0020C2D0[];
extern ObjectTable *D_001F5E10;

extern void func_14CC38(void);
extern void func_02D140(Tbl *t, void *value, unsigned int first, int other, unsigned int second, int extra);
extern void func_09E0D0(struct Link *node, int value);
extern void func_1502E0(void);
extern void func_150350(void);
extern void func_031DC8(u32 *output, const u8 *source, u32 mask);
extern void func_14F990(void);

static __inline__ Object *FindObject(u32 key)
{
    ObjectTable *table = D_001F5E10;
    u32 i;

    for (i = 0; i < table->count; i++) {
        if (table->objects[i].key == key)
            return &table->objects[i];
    }
    return 0;
}

void func_1503E8(void)
{
    Controller *c = &D_0037DA58;
    Object *object;
    Part *part;
    Part *end;

    c->active = 1;
    c->f488 = 6.0f * 6.0f;
    c->f48C = 0.2f * 0.2f;
    c->f490 = 0.6f;
    func_14CC38();
    func_02D140((Tbl *)c->pool, c->items, 0x100, 2, 8, 8);
    func_09E0D0((struct Link *)c->link, (int)D_0020C2D0);
    func_1502E0();
    func_150350();
    object = FindObject(0x5B5510B3);
    part = object->parts;
    end = part + object->part_count;
    for (; part != end; part++) {
        int size;
        u32 key = part->key;

        for (size = 0; size != 3; size++) {
            if (key == D_0020C1E0[size])
                break;
        }
        if (size != 3)
            func_031DC8(D_0037DA58.models[size], part->model, 0xFFFF);
    }
    func_14F990();
}
