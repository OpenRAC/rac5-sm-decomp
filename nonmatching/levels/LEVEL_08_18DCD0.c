/* LEVEL_08:0x18DCD0. Initialize the linked actor's beam registration. */
typedef struct {
    char pad_00[0xC];
    int field_0C;
    int field_10;
    int field_14;
    char pad_18[0x1C];
} StyleRecord;

typedef struct {
    char pad_00[4];
    StyleRecord *styles;
    char pad_08[0x37];
    unsigned char rear;
} StyleInfo;

typedef struct {
    char pad_00[0x30];
    float position[3];
    char pad_3C[4];
    StyleInfo *style;
    unsigned char style_index;
    char pad_45[0x1F];
    unsigned int flags;
} Owner;

typedef struct {
    void *owner;
    int extra;
    char pad_08[0x10];
    unsigned char flags;
    char pad_19[3];
} OwnerSlot;

typedef struct {
    char pad_00[0x58];
    OwnerSlot *slots;
} Peer;

typedef struct {
    char pad_00[0x2C];
    Peer *peer;
    char pad_30[4];
    void *link;
} ObjectRecord;

typedef struct {
    unsigned short id;
    char pad_02;
    unsigned char table;
    Owner *owner;
    float start[3];
    float end[3];
    unsigned char table_index;
    char pad_21;
    unsigned short flags;
    char pad_24[0x31];
    unsigned char slot;
} Beam;

typedef struct {
    char pad_00[0x45];
    unsigned char mode;
    char pad_46[0xE];
    ObjectRecord *record;
    Beam *beam;
} Obj;

typedef struct {
    char data[0x68];
} BeamTable;

extern BeamTable D_0027E978[];
extern int func_183368(Peer *peer, Obj *owner, ObjectRecord *record, float f10, float f14);
extern void func_09D190(BeamTable *table, Beam *beam, float *start, float *end, unsigned int flags);

static __inline__ void Vec3_Add(float *dst, const float *a, const float *b)
{
    dst[0] = a[0] + b[0];
    dst[1] = a[1] + b[1];
    dst[2] = a[2] + b[2];
}

void func_18DCD0(Obj *obj)
{
    float start[3];
    float end[3];
    ObjectRecord *record = obj->record;
    Beam *beam = obj->beam;
    Owner *owner;
    StyleRecord *style;
    unsigned int flags;
    unsigned int table_index;
    unsigned int owner_flags;
    unsigned int base_flags;

    if (record->peer != 0)
        beam->slot = func_183368(record->peer, obj, record, 1.0f, 1.0f);
    record->link = 0;

    owner = beam->owner;
    Vec3_Add(start, beam->start, owner->position);
    Vec3_Add(end, beam->end, owner->position);
    owner_flags = owner->flags;
    base_flags = owner_flags & 0x1420;
    style = &owner->style->styles[owner->style_index];
    flags = base_flags | 0x81;
    if (style->field_0C == 0)
        flags = base_flags | 1;
    if (style->field_10 != 0)
        flags |= 0x100;
    if (style->field_14 != 0)
        flags |= 0x200;
    if (owner->style->rear == 1)
        flags |= 0x800;
    if ((owner_flags >> 3) & 1)
        flags |= 0x400;
    table_index = beam->table_index;
    beam->table = table_index;
    func_09D190(&D_0027E978[table_index], beam, start, end, flags | beam->flags);

    if (obj->mode == 2)
        record->peer->slots[beam->slot].flags |= 4;
}
