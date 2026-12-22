/* RAC5 role
 * Symbol: func_19FA30
 * Name: SpawnObjectOnGroundNearPlayer
 * Kind: descriptive
 * Subsystem: Moby / Spawn placement
 * Confidence: high
 * Behavior: Creates one object of class 0x4F2901B6 on the ground near the
 *   player. It tries ten random points within 10 units, shifted 60 units along
 *   the player's facing vector and half a unit above the player; when the
 *   downward test over 40 units finds floor, the point is moved to it and the
 *   object is set up with the floor normal. If all fail it tests the player's
 *   own position, and at last a random point within 5 units and 9.5 units up
 *   with a fixed direction. It returns the object, or 0 when the last fallback
 *   was used or nothing could be created.
 * Evidence: func_01FD70 fills a distance and a 0x20-byte hit record whose
 *   first vector moves the point; D_0020F9F0 is the class registry searched
 *   for the key at +0x24 before func_07CB88 creates the object; func_1A0400
 *   receives the object, the caller's value, the position and the direction.
 *   D_0023E540 is the player record, with its actor at +0x59C and a facing
 *   vector at +0x1B4. What the caller's second argument selects is unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19FA30; one complete USA placement
 */

/* LEVEL_10.REL:0x19FA30 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Actor;

typedef struct {
    char pad00[0x1B4];
    Vec3 facing;
    char pad1C0[0x59C - 0x1C0];
    Actor *actor;
} Player;

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x44 - 0x28];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

typedef struct {
    Vec3 normal;
    unsigned short flags, part;
    void *owner;
    unsigned int kind;
    char pad18[8];
} FloorHit;

typedef struct Object Object;

extern Player D_0023E540;
extern Registry *D_0020F9F0;
extern Vec3 D_00220E08;

extern int rand(void);
extern float sqrtf(float x);
extern int func_01FD70(float *distance, FloorHit *hit, Vec3 *position, int flags, int mode, float range);
extern Object *func_07CB88(Entry *entry, unsigned int key, void *owner, int flags);
extern void func_1A0400(Object *object, int target, Vec3 *position, Vec3 *normal);

static inline float Random(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static inline Player *GetPlayer(void)
{
    return &D_0023E540;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Add(Vec3 *d, const Vec3 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

static inline void AddScaled(Vec3 *d, const Vec3 *s, float k)
{
    d->x += s->x * k;
    d->y += s->y * k;
    d->z += s->z * k;
}

static inline void AddScaledPlanar(Vec3 *d, const Vec3 *s, float k)
{
    d->x += s->x * k;
    d->z += s->z * k;
}

static inline Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_0020F9F0->count; i++) {
        if (D_0020F9F0->entries[i].key == key)
            return &D_0020F9F0->entries[i];
    }
    return 0;
}

static inline Object *Create(unsigned int key, void *owner)
{
    Entry *entry = FindEntry(key);

    if (entry == 0)
        return 0;
    return func_07CB88(entry, key, owner, 0xFF);
}

static inline void PickOffset(Vec3 *offset, float radius)
{
    float half;

    offset->z = RandomRange(-radius, radius);
    half = sqrtf(radius * radius - offset->z * offset->z);
    offset->x = RandomRange(-half, half);
}

Object *func_19FA30(void *owner, int target)
{
    Vec3 position;
    Vec3 up;
    FloorHit hit;
    float distance;
    Object *object;
    Object *fallback;
    unsigned int i;

    for (i = 0; i < 10; i++) {
        PickOffset(&position, 10.0f);
        AddScaledPlanar(&position, &GetPlayer()->facing, 60.0f);
        position.y = 0.5f;
        Add(&position, &D_0023E540.actor->position);
        if (func_01FD70(&distance, &hit, &position, 0x828, 0, 40.0f)) {
            Copy(&up, &hit.normal);
            AddScaled(&position, &hit.normal, -distance);
            object = Create(0x4F2901B6, owner);
            if (object != 0)
                func_1A0400(object, target, &position, &up);
            return object;
        }
    }
    Copy(&position, &D_0023E540.actor->position);
    position.y += 0.5f;
    if (func_01FD70(&distance, &hit, &position, 0x828, 0, 40.0f)) {
        Copy(&up, &hit.normal);
        AddScaled(&position, &hit.normal, -distance);
        object = Create(0x4F2901B6, owner);
        if (object != 0)
            func_1A0400(object, target, &position, &up);
        return object;
    }
    PickOffset(&position, 5.0f);
    position.y = 9.5f;
    position.x += D_0023E540.actor->position.x;
    position.z += D_0023E540.actor->position.z;
    fallback = Create(0x4F2901B6, owner);
    if (fallback != 0)
        func_1A0400(fallback, target, &position, &D_00220E08);
    return 0;
}
