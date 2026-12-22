/* RAC5 role
 * Symbol: func_161148
 * Name: InitBoltController
 * Kind: descriptive
 * Subsystem: Pickups / Bolt controller
 * Confidence: high
 * Behavior: Marks the controller D_003AC358 active, stores three float
 *   parameters, sets up its item pool of 0x100 entries and its list link, and
 *   fills its sound tables. It then looks up the object with key 0x5B5510B3 in
 *   the level object table and, for every part whose key is one of the three
 *   in D_00236E60, sets up the matching model of the controller with
 *   func_035700. Finally it calls func_1606F0.
 * Evidence: func_15D998 belongs to the BoltController source folder,
 *   func_02E128 fills a pool header and func_0A4D30 initializes a link node.
 *   The object table is the global D_002201B0 with a stride of 0x44 per object
 *   and 0x34 per part. The meaning of the three stored floats is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x161148; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x161148 */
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

extern Controller D_003AC358;
extern const u32 D_00236E60[3];
extern char D_00236F50[];
extern ObjectTable *D_002201B0;

extern void func_15D998(void);
extern void func_02E128(Tbl *t, void *value, unsigned int first, int other, unsigned int second, int extra);
extern void func_0A4D30(struct Link *node, int value);
extern void func_161040(void);
extern void func_1610B0(void);
extern void func_035700(u32 *output, const u8 *source, u32 mask);
extern void func_1606F0(void);

static __inline__ Object *FindObject(u32 key)
{
    ObjectTable *table = D_002201B0;
    u32 i;

    for (i = 0; i < table->count; i++) {
        if (table->objects[i].key == key)
            return &table->objects[i];
    }
    return 0;
}

void func_161148(void)
{
    Controller *c = &D_003AC358;
    Object *object;
    Part *part;
    Part *end;

    c->active = 1;
    c->f488 = 6.0f * 6.0f;
    c->f48C = 0.2f * 0.2f;
    c->f490 = 0.6f;
    func_15D998();
    func_02E128((Tbl *)c->pool, c->items, 0x100, 2, 8, 8);
    func_0A4D30((struct Link *)c->link, (int)D_00236F50);
    func_161040();
    func_1610B0();
    object = FindObject(0x5B5510B3);
    part = object->parts;
    end = part + object->part_count;
    for (; part != end; part++) {
        int size;
        u32 key = part->key;

        for (size = 0; size != 3; size++) {
            if (key == D_00236E60[size])
                break;
        }
        if (size != 3)
            func_035700(D_003AC358.models[size], part->model, 0xFFFF);
    }
    func_1606F0();
}
