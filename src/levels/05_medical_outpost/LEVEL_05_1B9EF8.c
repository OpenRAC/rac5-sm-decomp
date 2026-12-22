/* RAC5 role
 * Symbol: func_1B9EF8
 * Name: BindStaticEmitterRecords
 * Kind: inferred
 * Subsystem: Effects / Setup
 * Confidence: medium
 * Behavior: Gives an object its two shared records on first use. When the
 *   pointer at +0x10 is empty it is set to D_0038FC30, that holder is marked
 *   active and gets the record D_0038FC08 of kind 5 with two vectors copied
 *   from constant tables, and the scale at +0x28 becomes 0.5. When the pointer
 *   at +0x0C is empty the same is done with D_0038FC00 and D_0038FBD8, whose
 *   first vector is (0, -0.5, 0, 0). The word at +0x14 is always cleared.
 * Evidence: Callers run it on a record of their own object before they use
 *   it. The two holders and the two records are separate static objects of the
 *   module. What kind 5 means and what the vectors control is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1B9EF8; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1B9EF8 */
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

extern Holder D_0038FC30;
extern Holder D_0038FC00;
extern Record D_0038FC08;
extern Record D_0038FBD8;
extern const Vec4 D_00216130;
extern const Vec4 D_00216158;
extern const Vec4 D_002160E8;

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

void func_1B9EF8(Object *object)
{
    if (object->first == 0) {
        object->first = &D_0038FC30;
        D_0038FC30.active = 1;
        object->first->record = &D_0038FC08;
        D_0038FC08.kind = 5;
        Copy(&D_0038FC08.b, &D_00216158);
        Copy(&D_0038FC08.a, &D_00216130);
        object->scale = 0.5f;
    }
    if (object->second == 0) {
        object->second = &D_0038FC00;
        D_0038FC00.active = 1;
        object->second->record = &D_0038FBD8;
        D_0038FBD8.kind = 5;
        Copy(&D_0038FBD8.b, &D_002160E8);
        Set(&D_0038FBD8.a, 0.0f, -0.5f, 0.0f, 0.0f);
    }
    object->reset = 0;
}
