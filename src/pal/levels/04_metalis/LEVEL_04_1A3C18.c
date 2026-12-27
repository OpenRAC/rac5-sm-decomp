/* RAC5 role
 * Symbol: func_1A3C18
 * Name: BumpTouchingObjects
 * Kind: inferred
 * Subsystem: Hazards / Contact
 * Confidence: medium
 * Behavior: Goes through the contacts of a sensor object while the hazard is
 *   active. For each touched object within 0.75 units in the horizontal plane
 *   it finds the direction to it, and if that object has a hit handler and the
 *   hazard is not in its own recent list it throws up a dust burst, deals 3
 *   points of damage, plays a sound and pushes the object along that
 *   direction. The hazard is then put in the list for 12 frames.
 * Evidence: The hit handler is slot 0x20 of the method table and the push
 *   function comes from the second word of each contact. func_1F4B58 searches
 *   a list of at most eight items, func_1F4BE0 adds one with a timer and
 *   func_1F4AD0 counts the timers down. func_109270 receives the burst, the
 *   particle count and two spacings, and D_00231818 is the direction used when
 *   both objects are at the same place.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1A5078
 */

/* LEVEL_04.REL:0x1A5078 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Object Object;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Planar;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Object *target, int element, float damage, int hitClass, Vec3 *pos, Vec3 *dir, Object *source);
} Methods;

typedef struct {
    Object *items[8];
    unsigned char timers[8];
    unsigned char count;
} RecentList;

typedef struct {
    char pad_00[8];
    float dust;
    RecentList recent;
} State;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Methods *methods;
    char pad_44;
    unsigned char state;
    char pad_46[0x12];
    void *data;
};

typedef struct {
    void *slot_00;
    void (*push)(Object *target, Object *source, Planar *offset, int a, int b);
} Reaction;

typedef struct {
    Object *object;
    Reaction *reaction;
} Contact;

typedef struct {
    Contact contacts[8];
    char pad_40[4];
    unsigned char count;
} ContactList;

typedef struct {
    char pad_00[0x14];
    float setting[4];
} SoundPreset;

typedef struct {
    Vec3 position;
    float spread;
    float size;
    float low;
    float high;
    float floor;
    char *table;
} Burst;

extern int D_00221FFC[1];
extern SoundPreset *D_00222000;
extern Vec3 D_00231818;
extern char D_0023E420[];

extern void func_1F4AD0(RecentList *list);
extern int func_1F4B58(RecentList *list, Object *object);
extern void func_1F4BE0(RecentList *list, Object *object, int time);
extern void func_109270(int system, Burst *burst, int count, float first, float spacing);
extern void func_083E30(Object *object, SoundPreset *sound, int a, int b, int c, int d, int e, int f, float f0, float f1, float f2, float f3);
extern float sqrtf(float x);
extern float floorf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void PlayPreset(Object *object, SoundPreset *sound)
{
    if (sound)
        func_083E30(object, sound, 0, 0, 0, 0, 0, 1,
                    sound->setting[0], sound->setting[1], sound->setting[2], sound->setting[3]);
}

static __inline__ void Flatten(Planar *out, const Vec3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void Subtract(Planar *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void Normalise(Planar *v, float square)
{
    if (square > 0x1p-22f) {
        float inv = 1.0f / Sqrt(square);

        v->x *= inv;
        v->z *= inv;
    } else {
        Flatten(v, &D_00231818);
    }
}

static __inline__ void Emit(int system, Burst *burst, float *pending, float rate, float interval, float least)
{
    float before = *pending;
    float total = before + rate;
    float whole = floorf(total);

    if (whole > least) {
        func_109270(system, burst, (int)whole, (1.0f - before) * interval, interval);
        *pending = total - whole;
    } else {
        *pending = total;
    }
}

static __inline__ void Scale(Planar *out, const Planar *in, float k)
{
    out->x = in->x * k;
    out->z = in->z * k;
}

static __inline__ void Bump(Object *object, Contact *contact, const Planar *direction)
{
    Object *target = contact->object;
    State *state = object->data;

    if (target->methods->hit && !func_1F4B58(&state->recent, object)) {
        Burst burst;
        Planar offset;

        burst.position.x = target->position.x;
        burst.position.z = target->position.z;
        burst.position.y = object->position.y + 0.15f;
        burst.spread = 0.0f;
        burst.size = 0.3f;
        burst.low = -0.5f;
        burst.high = 0.5f;
        burst.floor = object->position.y;
        burst.table = D_0023E420;
        Emit(D_00221FFC[0], &burst, &state->dust, (5.3333335f * STEP), (0.1875f / STEP), 0.0f);
        target->methods->hit(target, 2, 3.0f, 1, 0, 0, object);
        PlayPreset(object, D_00222000);
        Scale(&offset, direction, 0.32f);
        contact->reaction->push(target, object, &offset, 0, 0);
        func_1F4BE0(&state->recent, object, 12);
    }
}

void func_1A3C18(Object *object, Object *other)
{
    unsigned int i;
    unsigned int count;
    const Vec3 *position;

    if (object->state == 0)
        return;
    position = &object->position;
    func_1F4AD0(&((State *)object->data)->recent);
    count = ((ContactList *)other->data)->count;
    for (i = 0; i < count; i++) {
        Contact *contact = &((ContactList *)other->data)->contacts[i];
        Planar direction;
        float square;

        Subtract(&direction, &contact->object->position, position);
        square = direction.x * direction.x + direction.z * direction.z;
        if (square <= 0.5625f) {
            Normalise(&direction, square);
            Bump(object, contact, &direction);
        }
    }
}
