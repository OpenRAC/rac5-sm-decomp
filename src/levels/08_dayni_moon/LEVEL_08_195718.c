/* RAC5 role
 * Symbol: func_195718
 * Name: IndexVisibleSetSlots
 * Kind: descriptive
 * Subsystem: World / Spatial index
 * Confidence: medium
 * Behavior: Finds the set with class id 0x663778B5 and refreshes each of its
 *   placed objects. Then, for each slot that is enabled and lies inside the
 *   box given by a center and half sizes, it caches a record built from the
 *   slot, computes the slot's bounds and, when it is not indexed yet, inserts
 *   them in one of two spatial indexes chosen by whether the bounds are wider
 *   or deeper than 8 units.
 * Evidence: func_12B7C0 tests the slot position against the two arguments as
 *   center and half extents, func_195070 builds the record, func_089D30 fills
 *   the two corners, and func_09D190 inserts them in the 0x68-byte index
 *   records at D_0027E978. The value 0xFFFF marks a slot without an index
 *   handle; what the set represents is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x195718; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x195718 */
typedef struct Mod {
    char pad_00[0x24];
    unsigned int hash;
    char pad_28[0x1C];
} Mod;

typedef struct Mgr {
    char pad_00[0x34];
    Mod *mods;
    unsigned int nmods;
} Mgr;

typedef struct Cell {
    char pad_00[0xCC];
} Cell;

typedef struct Info {
    unsigned short tag;
    char pad_02;
    unsigned char big;
    void *link;
    void *value;
} Info;

typedef struct Slot {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x1C];
    Info *info;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0x18];
} Slot;

typedef struct Rec {
    char pad_00[0x68];
} Rec;

typedef struct Set {
    char pad_00[0xC];
    Slot *slots;
    char pad_10[0x20];
    int nslots;
    char pad_34[8];
    unsigned char ncells;
} Set;

extern Mgr *D_0024FC50;
extern Cell *D_003E6C80;
extern Rec D_0027E978[];

extern void func_0AA470(void *obj);
extern int func_12B7C0(float *p, void *a, void *b);
extern void *func_195070(Slot *s);
extern int func_089D30(void *a, void *b, void *c);
extern void func_09D190(Rec *rec, Info *info, float *lo, float *hi, unsigned int flags);

static __inline__ Mod *FindMod(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50->nmods; i++) {
        if (D_0024FC50->mods[i].hash == hash)
            return &D_0024FC50->mods[i];
    }
    return 0;
}

static __inline__ int IsFree(Info *info)
{
    return info->tag == 0xFFFF;
}

static __inline__ int IsBig(float width, float depth)
{
    if (8.0f < width || 8.0f < depth)
        return 1;
    return 0;
}

static __inline__ void Insert(int big, Info *info, float *lo, float *hi)
{
    func_09D190(&D_0027E978[big], info, lo, hi, 0x1511);
}

void func_195718(void *a, void *b)
{
    float lo[3];
    float hi[3];
    Set *set;
    Cell *c;
    Cell *cend;
    Slot *s;
    Slot *end;
    Info *info;
    int big;

    set = (Set *)FindMod(0x663778B5);
    c = D_003E6C80;
    cend = c + set->ncells;
    for (; c != cend; c++)
        func_0AA470(c);
    s = set->slots;
    end = s + set->nslots;
    for (; s != end; s++) {
        if (!(s->flags & 1))
            continue;
        if (func_12B7C0(s->pos, a, b) == 0)
            continue;
        info = s->info;
        info->value = func_195070(s);
        if (!IsFree(info))
            continue;
        if (func_089D30(lo, hi, info->link) == 0)
            continue;
        big = IsBig(hi[0] - lo[0], hi[2] - lo[2]);
        info->big = big;
        Insert(big, info, lo, hi);
    }
}
