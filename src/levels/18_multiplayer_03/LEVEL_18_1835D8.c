/* RAC5 role
 * Symbol: func_1835D8
 * Name: BindStaticEmitterRecords
 * Kind: inferred
 * Subsystem: Effects / Setup
 * Confidence: medium
 * Behavior: Gives an object its two shared records on first use. When the
 *   pointer at +0x10 is empty it is set to D_002E5C80, that holder is marked
 *   active and gets the record D_002E5C58 of kind 5 with two vectors copied
 *   from constant tables, and the scale at +0x28 becomes 0.5. When the pointer
 *   at +0x0C is empty the same is done with D_002E5C50 and D_002E5C28, whose
 *   first vector is (0, -0.5, 0, 0). The word at +0x14 is always cleared.
 * Evidence: Callers run it on a record of their own object before they use
 *   it. The two holders and the two records are separate static objects of the
 *   module. What kind 5 means and what the vectors control is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1835D8; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x1835D8 */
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

extern Holder D_002E5C80;
extern Holder D_002E5C50;
extern Record D_002E5C58;
extern Record D_002E5C28;
extern const Vec4 D_001D9760;
extern const Vec4 D_001D9788;
extern const Vec4 D_001D9718;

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

void func_1835D8(Object *object)
{
    if (object->first == 0) {
        object->first = &D_002E5C80;
        D_002E5C80.active = 1;
        object->first->record = &D_002E5C58;
        D_002E5C58.kind = 5;
        Copy(&D_002E5C58.b, &D_001D9788);
        Copy(&D_002E5C58.a, &D_001D9760);
        object->scale = 0.5f;
    }
    if (object->second == 0) {
        object->second = &D_002E5C50;
        D_002E5C50.active = 1;
        object->second->record = &D_002E5C28;
        D_002E5C28.kind = 5;
        Copy(&D_002E5C28.b, &D_001D9718);
        Set(&D_002E5C28.a, 0.0f, -0.5f, 0.0f, 0.0f);
    }
    object->reset = 0;
}
