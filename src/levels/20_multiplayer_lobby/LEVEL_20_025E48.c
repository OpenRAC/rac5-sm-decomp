/* RAC5 role
 * Symbol: func_025E48
 * Name: BreakLevelProp
 * Kind: descriptive
 * Subsystem: Level props / Breaking
 * Confidence: medium
 * Behavior: Breaks a prop unless its first flag bit is set, in which case it
 *   returns 1. The prop's scale is the length of its third matrix axis. It
 *   plays the break effect at the scaled center of the part, plays the item's
 *   sound if there is one, then either sets the item's bit in the record mask
 *   and swaps the prop to the model D_00137F48, or clears the record's active
 *   bit and frees its proxy slot. Finally it throws the item's debris pieces
 *   with random velocities and returns 3.
 * Evidence: A neighboring function fills the same item, record and prop
 *   tables; the sound goes through the positional sound import; func_073C78
 *   frees a slot of D_00135D78. rand feeds func_02CEA8, whose result vector
 *   goes to func_02D008 with the record color. What the two effect helpers
 *   show was not checked.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x025E48; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x025E48 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct Matrix4 {
    Vec4 x, y, z, pos;
} Matrix4;

typedef struct Matrix43 {
    Vec3 x, y, z, pos;
} Matrix43;

typedef struct PartInfo {
    char pad_00[0x58];
    Vec3 center;
    float size;
} PartInfo;

typedef struct Part {
    char pad_00[0x14];
    const PartInfo *info;
    char pad_18[0x1C];
} Part;

typedef struct Model {
    char pad_00[4];
    Part *parts;
} Model;

typedef struct Prop {
    Matrix4 matrix;
    const Model *model;
    unsigned char part;
    unsigned char flags;
    unsigned short record;
} Prop;

typedef struct GDE_Sound GDE_Sound;

typedef struct Item {
    int first;
    int count;
    int bit;
    GDE_Sound *sound;
} Item;

typedef struct Handle {
    unsigned short index;
    unsigned char kind;
    unsigned char bank;
} Handle;

typedef struct Record {
    char pad_00[0x54];
    Handle slot;
    Prop *owner;
    unsigned int color;
    char pad_60;
    unsigned char flag;
    unsigned char extra;
    unsigned char mask;
} Record;

typedef struct Entry {
    char pad_00[0x10];
    char *records;
    int count;
} Entry;

typedef struct Level {
    char pad_00[0x24];
    Entry *entries;
} Level;

typedef struct Debris {
    char pad_00[0x10];
    float size;
    char pad_14[0xC4];
    Vec3 direction;
} Debris;

typedef struct Emitter {
    char pad_00[0x20];
    Debris *debris;
} Emitter;

typedef struct PropTable {
    Item *items;
    int count;
    unsigned char ids[0x100];
    Prop *props;
    char pad_10C[0x10];
    Emitter emitter;
} PropTable;

typedef struct Pool {
    char pad_00[0x68];
} Pool;

extern Level *D_00116F80;
extern unsigned int D_001041C4;
extern PropTable D_00137DF0;
extern const Model D_00137F48;
extern Pool D_00135D78[];

extern int SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
    GDE_Sound *sound, const Vec3 *position, float gain, void *out, unsigned int flags);
extern float sqrtf(float value);
extern int rand(void);
extern void func_0DDB50(Matrix4 *out, void *context, const Matrix4 *in, float x, float y, float z);
extern void func_0DDD60(Matrix43 *out, void *context, const Matrix4 *in, float x, float y, float z);
extern void func_025CB8(float size, Vec3 *position);
extern void func_073C78(Pool *pool, unsigned int index);
extern float func_02CEA8(Vec4 *out, const Emitter *emitter, const Vec3 *direction, const Matrix43 *matrix,
                         float scale, float seed);
extern Vec3 *func_02D008(const Emitter *emitter, int index, const Matrix43 *matrix, float scale,
                         const Vec4 *velocity, unsigned int color);
extern void func_025D80(Vec3 *position, float size);

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ Record *GetRecord(const Prop *prop)
{
    Entry *entry = &D_00116F80->entries[D_00137DF0.ids[prop->part]];

    return (Record *)(entry->records + prop->record * 4);
}

static __inline__ void Translate(Matrix4 *out, const Matrix4 *in, const Vec3 *v)
{
    func_0DDB50(out, 0, in, v->x, v->y, v->z);
}

static __inline__ void Scale(Matrix43 *out, const Matrix4 *in, float s)
{
    func_0DDD60(out, 0, in, s, s, s);
}

static __inline__ void Release(Pool *pool, unsigned short *index)
{
    if (*index != 0xFFFF) {
        func_073C78(pool, *index);
        *index = 0xFFFF;
    }
}

static __inline__ void FreeSlot(Handle *h)
{
    Release(&D_00135D78[h->bank], &h->index);
}

static __inline__ void RandomVelocity(Vec4 *out, const Emitter *emitter, int index, const Matrix43 *matrix, float scale)
{
    float seed = (float)rand();

    func_02CEA8(out, emitter, &emitter->debris[index].direction, matrix, scale, seed);
}

int func_025E48(Prop *prop)
{
    Matrix4 center;
    Matrix43 rotation;
    Vec4 velocity;
    const PartInfo *info;
    Item *item;
    Record *record;
    Vec3 *position;
    const Debris *debris;
    float scale;
    int i;
    int end;

    if (prop->flags & 1)
        return 1;
    item = &D_00137DF0.items[prop->part];
    record = GetRecord(prop);
    scale = Length(&prop->matrix.z.xyz);
    info = prop->model->parts[prop->part].info;
    Translate(&center, &prop->matrix, &info->center);
    func_025CB8(scale * info->size, &center.pos.xyz);
    if (item->sound != 0)
        SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(item->sound, &prop->matrix.pos.xyz, 0.0f, 0,
                                                                       D_001041C4);
    if (item->bit >= 0) {
        record->mask = 1 << item->bit;
        prop->model = &D_00137F48;
    } else {
        record->flag &= ~1;
        FreeSlot(&record->slot);
    }
    if (item->count != 0) {
        Scale(&rotation, &prop->matrix, 1.0f / scale);
        i = item->first;
        end = i + item->count;
        do {
            RandomVelocity(&velocity, &D_00137DF0.emitter, i, &rotation, scale);
            position = func_02D008(&D_00137DF0.emitter, i, &rotation, scale, &velocity, record->color);
            if (position != 0) {
                debris = &D_00137DF0.emitter.debris[i];
                func_025D80(position, scale * debris->size);
            }
            i++;
        } while (i != end);
    }
    return 3;
}
