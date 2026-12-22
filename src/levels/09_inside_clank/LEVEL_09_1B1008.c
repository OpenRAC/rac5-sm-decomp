/* RAC5 role
 * Symbol: func_1B1008
 * Name: BindStaticEmitterRecords
 * Kind: inferred
 * Subsystem: Effects / Setup
 * Confidence: medium
 * Behavior: Gives an object its two shared records on first use. When the
 *   pointer at +0x10 is empty it is set to D_00380088, that holder is marked
 *   active and gets the record D_00380060 of kind 5 with two vectors copied
 *   from constant tables, and the scale at +0x28 becomes 0.5. When the pointer
 *   at +0x0C is empty the same is done with D_00380058 and D_00380030, whose
 *   first vector is (0, -0.5, 0, 0). The word at +0x14 is always cleared.
 * Evidence: Callers run it on a record of their own object before they use
 *   it. The two holders and the two records are separate static objects of the
 *   module. What kind 5 means and what the vectors control is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1B1008; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1B1008 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Record {
    unsigned int kind;
    Vec4 a;
    Vec4 b;
} Record;

typedef struct Holder {
    unsigned char active;
    Record *record;
} Holder;

typedef struct Object {
    char pad_00[0x0C];
    Holder *second;
    Holder *first;
    unsigned int reset;
    char pad_18[0x10];
    float scale;
} Object;

extern Holder D_00380088;
extern Holder D_00380058;
extern Record D_00380060;
extern Record D_00380030;
extern const Vec4 D_00211B80;
extern const Vec4 D_00211BA8;
extern const Vec4 D_00211B38;

static __inline__ void Copy(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Set(Vec4 *d, float x, float y, float z, float w)
{
    d->x = x;
    d->y = y;
    d->z = z;
    d->w = w;
}

void func_1B1008(Object *object)
{
    if (object->first == 0) {
        object->first = &D_00380088;
        D_00380088.active = 1;
        object->first->record = &D_00380060;
        D_00380060.kind = 5;
        Copy(&D_00380060.b, &D_00211BA8);
        Copy(&D_00380060.a, &D_00211B80);
        object->scale = 0.5f;
    }
    if (object->second == 0) {
        object->second = &D_00380058;
        D_00380058.active = 1;
        object->second->record = &D_00380030;
        D_00380030.kind = 5;
        Copy(&D_00380030.b, &D_00211B38);
        Set(&D_00380030.a, 0.0f, -0.5f, 0.0f, 0.0f);
    }
    object->reset = 0;
}
