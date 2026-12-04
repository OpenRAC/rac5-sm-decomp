/* LEVEL_02 0x15D660. BotFlinger initializer. The pinned USA link
   gives 788 bytes for a 776-byte body and 122 differing words from
   +0. The named memset site agrees. Reopen with the registration
   record and the initializer's stack point lifetimes. Retain the
   retail scale update when its global flag is set. */

typedef struct LevelObject LevelObject;
typedef struct {
    float x, y, z;
} Vec3;
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char reserved[0x0c];
    int flag_0c;
    int flag_10;
    int flag_14;
    char reserved_18[0x1c];
} ClassRecord;

typedef struct {
    char reserved[4];
    const ClassRecord *records;
    char reserved_08[0x37];
    unsigned char flag_3f;
} ClassDefinition;

typedef struct {
    char reserved[0x40];
    int type;
    float scale;
} LinkedReference;

typedef struct {
    char reserved[0x10];
    Vec3 position;
    char reserved_1c[0x28];
} ObjectRegistration;

typedef struct {
    char reserved[0xdc];
    void (*update)(LevelObject *);
    void (*draw)(LevelObject *);
} ObjectCallbacks;

typedef struct {
    char reserved[8];
    float rate;
    char reserved_0c[0x40];
    unsigned int link_4c;
    ObjectRegistration registration;
    char reserved_94[0x32];
    unsigned char scaled;
    char reserved_c7[5];
    unsigned int link_cc;
} ObjectProperties;

typedef struct {
    int word_00;
    char reserved_04[0x0a];
    unsigned char kind;
    unsigned char distance_class;
    LevelObject *owner;
    void *link;
} SpatialNode;

typedef struct {
    char reserved[0xb4];
    SpatialNode node;
    char reserved_cc[0x30];
} ObjectState;

struct LevelObject {
    char reserved[0x40];
    const ClassDefinition *definition;
    unsigned char record_index;
    char reserved_45[3];
    ObjectCallbacks *callbacks;
    char reserved_4c[8];
    ObjectProperties *properties;
    ObjectState *state;
    char reserved_5c[8];
    unsigned int flags;
    char reserved_68[0xe];
    unsigned char field_76;
    unsigned char field_77;
};

typedef struct {
    char reserved[0x68];
} NodeBucket;

typedef struct {
    char reserved[0x0c];
    unsigned char *data;
    char reserved_10[0x14];
    unsigned int key;
    char reserved_28[8];
    unsigned int units;
    char reserved_34[0x10];
} AssetRecord;

typedef struct {
    char reserved[0x34];
    const AssetRecord *records;
    unsigned int count;
} AssetTable;

extern unsigned int D_0021BD54;
extern unsigned char D_0020B12C;
extern const Vec3 D_0022CDF8;
extern NodeBucket D_00246BF8[];
extern unsigned int D_002AF2DC;
extern unsigned int D_0021C44C;
extern unsigned char *D_0021C450;
extern unsigned char *D_0021C454;
extern AssetTable *D_0021BD50;

extern void func_160268(LevelObject *, unsigned char, unsigned char);
extern void func_15F9B0(LevelObject *);
extern void func_15FAC0(LevelObject *);
extern void func_090250(ObjectRegistration *, unsigned char, unsigned char);
extern int func_092660(ObjectCallbacks *, ObjectRegistration *);
extern int func_088610(Vec4 *, Vec4 *, LevelObject *);
extern void func_09BC40(NodeBucket *, SpatialNode *, Vec4 *, Vec4 *, unsigned int);
extern void *memset(void *, int, unsigned int);

static __inline__ void copy_vector(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int func_15D660(LevelObject *object)
{
    ObjectProperties *properties = object->properties;
    ObjectState *state;
    SpatialNode *node;
    const ClassRecord *record;
    unsigned int flags;
    Vec4 lower, upper;

    if (properties->link_4c) {
        LinkedReference *link =
            (LinkedReference *)(D_0021BD54 + properties->link_4c);
        properties->link_4c = link->type ? (unsigned int)link : 0;
    }
    if (properties->scaled && properties->link_cc)
        properties->link_cc += D_0021BD54;
    if (D_0020B12C) {
        LinkedReference *link = (LinkedReference *)properties->link_cc;
        link->scale += link->scale;
    }

    func_160268(object, 2, 0);
    properties->rate *= 0.033333335f;
    object->field_76 = 8;
    object->field_77 = 32;
    object->callbacks->update = func_15F9B0;
    object->callbacks->draw = func_15FAC0;
    func_090250(&properties->registration, 6, 4);
    func_092660(object->callbacks, &properties->registration);
    copy_vector(&properties->registration.position, &D_0022CDF8);

    state = object->state;
    node = &state->node;
    memset(state, 0, sizeof(*state));
    node->owner = object;
    node->kind = 2;
    node->link = 0;
    node->word_00 = 0;
    record = &object->definition->records[object->record_index];
    flags = object->flags & 0x1420;
    flags |= record->flag_0c ? 0x81 : 1;
    if (record->flag_10)
        flags |= 0x100;
    if (record->flag_14)
        flags |= 0x200;
    if (object->definition->flag_3f == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;
    flags |= 0x10;
    if (func_088610(&lower, &upper, node->owner)) {
        int far = upper.x - lower.x > 8.0f || upper.z - lower.z > 8.0f;
        node->distance_class = far;
        func_09BC40(&D_00246BF8[far], node, &lower, &upper, flags);
    }

    D_0021C44C = (D_0021C44C & 0xf800ffffu) | (D_002AF2DC << 16);
    if (!D_0021C450) {
        const AssetTable *table = D_0021BD50;
        const AssetRecord *record;
        unsigned int index;

        for (index = 0; index < table->count; ++index) {
            record = &table->records[index];
            if (record->key == 0x46b07a3e) {
                D_0021C450 = record->data;
                D_0021C454 = record->data + record->units * 0x80;
                return 1;
            }
        }
        return 0;
    }
    return 1;
}
