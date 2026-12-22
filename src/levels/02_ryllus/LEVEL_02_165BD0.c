/* RAC5 role
 * Symbol: func_165BD0
 * Name: HitCannonSprout
 * Kind: descriptive
 * Subsystem: Moby classes / Hit reactions
 * Confidence: medium
 * Behavior: Reacts to a hit unless the object is already in state 3. A
 *   missing source or a source of kind 1 or 9 puts the object in state 3 with
 *   its animation and returns 3. A source of the hero class puts it in state 2
 *   once, starts that animation and, when the hero is within 2.5 units,
 *   launches him with the two values of the target record. All other cases
 *   return 1.
 * Evidence: The callback is the fourth entry of the class table of
 *   CannonSprout. The class hash 0x9707D8E6 and the object D_0024C650 are the
 *   hero in other functions; func_06A000 sets a hero state with two values and
 *   the source object. The parameters two to five are not read.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x165BD0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x165BD0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x24];
    unsigned int hash;
    char pad_28[0x3F - 0x28];
    unsigned char kind;
} Class;

typedef struct {
    char pad_00[0x10];
    float speed;
    float height;
} Launch;

typedef struct {
    char pad_00[0x54];
    Launch *launch;
} Target;

typedef struct {
    char pad_00[0x18];
    Target *target;
} Record;

typedef struct {
    char pad_00[0x30];
    Vec4 position;
    Class *class_40;
    char pad_44;
    unsigned char state;
    char pad_46[0x58 - 0x46];
    Record *record;
} Moby;

extern Moby D_0024C650;

extern int func_06A000(Moby *hero, Moby *source, float speed, float height);
extern void func_0835F8(Moby *o, unsigned int index, float x, int a, int b, float y);

static __inline__ Moby *Hero(void)
{
    return &D_0024C650;
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int func_165BD0(Moby *o, int a1, int a2, int a3, int a4, Moby *source)
{
    Class *class_40;
    Launch *launch;
    Vec4 offset;

    if (o->state == 3)
        return 1;
    if (source == 0 || (class_40 = source->class_40)->kind == 9 || class_40->kind == 1) {
        o->state = 3;
        func_0835F8(o, 3, 0.15f, 0, 1, 0.0f);
        return 3;
    }
    if (class_40->hash != 0x9707D8E6)
        return 1;
    if (o->state == 2)
        return 1;
    o->state = 2;
    func_0835F8(o, 2, 0.15f, 0, 1, 0.0f);
    Subtract(&offset, &o->position, &Hero()->position);
    if (Dot(&offset, &offset) <= 6.25f) {
        launch = o->record->target->launch;
        func_06A000(&D_0024C650, o, launch->speed, launch->height);
    }
    return 1;
}
