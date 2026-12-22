/* RAC5 role
 * Symbol: func_1CE560
 * Name: BindStaticEmitterRecords
 * Kind: inferred
 * Subsystem: Effects / Setup
 * Confidence: medium
 * Behavior: Gives an object its two shared records on first use. When the
 *   pointer at +0x10 is empty it is set to D_003A1FA8, that holder is marked
 *   active and gets the record D_003A1F80 of kind 5 with two vectors copied
 *   from constant tables, and the scale at +0x28 becomes 0.5. When the pointer
 *   at +0x0C is empty the same is done with D_003A1F78 and D_003A1F50, whose
 *   first vector is (0, -0.5, 0, 0). The word at +0x14 is always cleared.
 * Evidence: Callers run it on a record of their own object before they use
 *   it. The two holders and the two records are separate static objects of the
 *   module. What kind 5 means and what the vectors control is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1CE560; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1CE560 */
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

extern Holder D_003A1FA8;
extern Holder D_003A1F78;
extern Record D_003A1F80;
extern Record D_003A1F50;
extern const Vec4 D_00233600;
extern const Vec4 D_00233628;
extern const Vec4 D_002335B8;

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

void func_1CE560(Object *object)
{
    if (object->first == 0) {
        object->first = &D_003A1FA8;
        D_003A1FA8.active = 1;
        object->first->record = &D_003A1F80;
        D_003A1F80.kind = 5;
        Copy(&D_003A1F80.b, &D_00233628);
        Copy(&D_003A1F80.a, &D_00233600);
        object->scale = 0.5f;
    }
    if (object->second == 0) {
        object->second = &D_003A1F78;
        D_003A1F78.active = 1;
        object->second->record = &D_003A1F50;
        D_003A1F50.kind = 5;
        Copy(&D_003A1F50.b, &D_002335B8);
        Set(&D_003A1F50.a, 0.0f, -0.5f, 0.0f, 0.0f);
    }
    object->reset = 0;
}
