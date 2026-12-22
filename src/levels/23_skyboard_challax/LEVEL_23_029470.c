/* RAC5 role
 * Symbol: func_029470
 * Name: BreakGroupPiece
 * Kind: descriptive
 * Subsystem: Gameplay / Breakable groups
 * Confidence: medium
 * Behavior: Handles a hit on one piece of a group of breakable parts and
 *   returns 1 when the piece already has its hit flag set. Otherwise it works
 *   from the length of the piece's impulse: it sends an effect at the piece,
 *   plays the group sound, and either marks the record with the group bit or
 *   hides the record and frees its handle. It then throws every debris child
 *   of the group, adds the group share to a pending total, passes the whole
 *   part of that total times func_026380 to func_127580, and returns 3.
 * Evidence: func_02FFD8 creates one debris record and func_08B278 releases a
 *   pool entry; SND_PlayPositionalSound is a named import. The group table at
 *   D_001FEBF0 is also walked by another accepted function of the same group
 *   code. What func_127580 pays out for the share is not established here.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x029470; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x029470 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float rows[12];
    float position[4];
} Matrix;

typedef struct {
    float rows[12];
} Basis;

typedef struct {
    Vec3 direction;
    float size;
} Motion;

typedef struct {
    int first_child;
    int child_count;
    int bit;
    void *sound;
} Slot;

typedef struct {
    char pad00[0x10];
    float speed;
    char pad14[0xC4];
    char spread[0xC];
} Child;

typedef struct {
    char pad00[0x1C];
    void *settings;
    Child *children;
    char pad24[0x18];
} Debris;

typedef struct {
    unsigned short index;
    unsigned char kind;
    unsigned char pool;
} Handle;

typedef struct {
    char pad00[0x54];
    Handle handle;
    char pad58[4];
    int color;
    char pad60;
    unsigned char flags;
    unsigned char count;
    unsigned char mask;
} Record;

typedef struct {
    char pad00[0x10];
    int *records;
    char pad14[4];
} Entry;

typedef struct {
    char pad00[0x24];
    Entry *entries;
} Level;

typedef struct {
    char pad00[0x58];
    Vec3 center;
    float scale;
} Instance;

typedef struct {
    char pad00[0x14];
    Instance *instance;
    char pad18[0x1C];
} Link;

typedef struct {
    int word;
    Link *links;
    char pad08[0x3C];
} Settings;

typedef struct {
    float matrix[8];
    Vec3 impulse;
    char pad2C[4];
    Vec3 position;
    char pad3C[4];
    Settings *settings;
    unsigned char slot;
    unsigned char flags;
    unsigned short offset;
} Atom;

typedef struct {
    Slot *slots;
    int count;
    unsigned char entries[256];
    Atom *atoms;
    int atom_count;
    float share;
    float pending;
    int effect;
    Debris debris;
} State;

typedef struct {
    char data[0x68];
} Pool;

extern State D_001FEBF0;
extern Settings D_001FED48;
extern Pool D_001FCB78[];
extern Level *D_001DA190;
extern unsigned int D_001C73B8;

extern int rand(void);
extern float sqrtf(float x);
extern float floorf(float x);
extern void SND_PlayPositionalSound(void *sound, const Vec3 *position, float volume, void **out, unsigned int flags) __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");
extern void func_1197B0(float x, float y, float z, float *out, int unused, const float *matrix);
extern void func_0292E0(float param, float *vec);
extern void func_08B278(Pool *pool, unsigned int index);
extern void func_119E40(Basis *out, void *unused, Atom *atom, float x, float y, float z);
extern float func_02FE78(Motion *out, Debris *debris, char *spread, Basis *basis, float unused, float seed);
extern Vec3 *func_02FFD8(Debris *debris, int index, Basis *basis, float speed, Motion *motion, int color);
extern void func_0293A8(Vec3 *in, float speed);
extern int func_026380(void);
extern void func_127580(void);

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ Entry *GetEntry(int index)
{
    Entry *entries = D_001DA190->entries;

    return &entries[index];
}

static __inline__ Record *GetRecord(Atom *atom)
{
    Entry *entry = GetEntry(D_001FEBF0.entries[atom->slot]);

    return (Record *)(entry->records + atom->offset);
}

static __inline__ void Free(Pool *pool, unsigned short *index)
{
    if (*index != 0xFFFF) {
        func_08B278(pool, *index);
        *index = 0xFFFF;
    }
}

static __inline__ void Release(Record *record)
{
    Free(&D_001FCB78[record->handle.pool], &record->handle.index);
}

static __inline__ void Place(Matrix *matrix, const Vec3 *point, Atom *atom)
{
    func_1197B0(point->x, point->y, point->z, matrix->rows, 0, atom->matrix);
}

static __inline__ void Orient(Basis *basis, Atom *atom, float scale)
{
    func_119E40(basis, 0, atom, scale, scale, scale);
}

static __inline__ void Aim(Debris *debris, int index, Basis *basis, Motion *motion, float speed, float seed)
{
    func_02FE78(motion, debris, debris->children[index].spread, basis, speed, seed);
}

static __inline__ Child *GetChild(int index)
{
    Child *children = D_001FEBF0.debris.children;

    return &children[index];
}

int func_029470(Atom *atom)
{
    Slot *slot;
    Record *record;
    Instance *instance;
    float speed;
    Matrix matrix;
    float whole;

    if (atom->flags & 1)
        return 1;
    slot = &D_001FEBF0.slots[atom->slot];
    record = GetRecord(atom);
    speed = Length(&atom->impulse);
    instance = atom->settings->links[atom->slot].instance;
    Place(&matrix, &instance->center, atom);
    func_0292E0(speed * instance->scale, matrix.position);
    if (slot->sound != 0)
        SND_PlayPositionalSound(slot->sound, &atom->position, 0.0f, 0, D_001C73B8);
    if (slot->bit >= 0) {
        record->mask = 1 << slot->bit;
        atom->settings = &D_001FED48;
    } else {
        record->flags &= ~1;
        Release(record);
    }
    if (slot->child_count != 0) {
        Basis basis;
        Motion motion;
        int i;
        int end;

        Orient(&basis, atom, 1.0f / speed);
        i = slot->first_child;
        end = i + slot->child_count;
        do {
            Vec3 *piece;

            Aim(&D_001FEBF0.debris, i, &basis, &motion, speed, rand());
            piece = func_02FFD8(&D_001FEBF0.debris, i, &basis, speed, &motion, record->color);
            if (piece != 0)
                func_0293A8(piece, speed * GetChild(i)->speed);
            i++;
        } while (i != end);
    }
    D_001FEBF0.pending += D_001FEBF0.share;
    whole = floorf(D_001FEBF0.pending);
    D_001FEBF0.pending -= whole;
    if (whole > 0.0f)
        ((void (*)(void *at, unsigned int amount))func_127580)(&matrix, (int)whole * func_026380());
    return 3;
}
