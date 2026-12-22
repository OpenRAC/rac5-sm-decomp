/* RAC5 role
 * Symbol: func_15F2A8
 * Name: CreateMegaCannonBeam
 * Kind: descriptive
 * Subsystem: Weapon / Mega Cannon
 * Confidence: medium
 * Behavior: Creates the beam shot of the mega cannon from its registry entry
 *   and links it to the firing gun and the client. It casts one ray from a
 *   point in front of the gun and four rays from points around it that meet
 *   147 units ahead; on the first hit it stores the impact point and, when a
 *   player like object or the object linked to it was hit, keeps that as the
 *   target. If the target refuses the hit the shot is destroyed again. Finally
 *   the three beam effects are started with a size of a quarter of the range.
 * Evidence: LEVEL_18:0x15DD60, which prepares the launch frame of the gun,
 *   is the caller and stores the returned shot. The registry key 0xE53BD51B
 *   selects the class through D_001B5D20, func_06EEF8 creates the object and
 *   func_06F008 destroys it, func_01F1E8 is the ray test that writes range and
 *   hit record, func_160A38 builds one beam. The classes behind the keys
 *   0xD6FAAEB5 and 0x72453199 and the result of func_159F28 are not identified
 *   by name.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x15F2A8; one complete USA placement
 */

/* LEVEL_18.REL:0x15F2A8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 forward;
    Vec4 side;
    Vec4 up;
    Vec4 position;
} Matrix;

typedef struct Object Object;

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
    char pad00[0xFC];
    unsigned char variant;
} Client;

typedef struct {
    char pad00[0x5C];
} Beam;

typedef struct {
    char pad00[0x58];
} BeamConfig;

typedef struct {
    Client *client;
    Object *owner;
    Object *target;
    Beam beams[3];
    unsigned char active;
    char pad121[3];
    Vec3 origin;
    int word_130;
    char pad134[0x13C - 0x134];
    int word_13C;
    int word_140;
    float range;
    Vec3 impact;
    char pad154[4];
    unsigned char hit;
    unsigned char variant;
} Shot;

struct Object {
    Matrix frame;
    Entry *entry;
    unsigned char pad44;
    unsigned char state;
    char pad46[0x54 - 0x46];
    Object **link;
    Shot *shot;
    char pad5C[0x70 - 0x5C];
    float life;
};

typedef struct {
    char pad00[0x10];
    Object *object;
    int type;
    char pad18[8];
} Hit;

extern Registry *D_001B5D20;
extern BeamConfig D_001BF278[2];
extern float D_001BF2D4;
extern int D_001BF380[4];

extern int func_01F1E8(float *range, Hit *hit, const Vec3 *from, const Vec3 *direction, float length, int mask, int mode, Object *ignore);
extern Object *func_06EEF8(Entry *entry, unsigned int key, Matrix *frame, int flags);
extern void func_06F008(Object *object, int now);
extern void func_1163F0(Client *client);
extern int func_159F28(Object *object);
extern void func_160A38(float size, Beam *beam, int texture, Vec3 *from, Vec3 *to, BeamConfig *config, Object *object);

static __inline__ Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001B5D20->count; i++) {
        if (D_001B5D20->entries[i].key == key)
            return &D_001B5D20->entries[i];
    }
    return 0;
}

static __inline__ Object *Create(unsigned int class_key, unsigned int key, Matrix *frame)
{
    Entry *entry = FindEntry(class_key);

    if (entry == 0)
        return 0;
    return func_06EEF8(entry, key, frame, 0xFF);
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ Vec3 *Position(Object *object)
{
    return (Vec3 *)&object->frame.position;
}

static __inline__ Vec3 *Forward(Object *object)
{
    return (Vec3 *)&object->frame.forward;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

Object *func_15F2A8(Object *owner, Client *client, Matrix *frame)
{
    Vec3 front;
    Vec3 upper;
    Vec3 lower;
    Vec3 right;
    Vec3 left;
    Vec3 upper_ray;
    Vec3 lower_ray;
    Vec3 right_ray;
    Vec3 left_ray;
    Vec3 end;
    Hit hit;
    float width;
    int i;
    Object *object = Create(0xE53BD51B, 0xE53BD51B, frame);

    if (object != 0) {
        Shot *shot = object->shot;

        object->state = 0;
        shot->target = 0;
        if (client != 0)
            func_1163F0(client);
        object->life = 30.0f;
        shot->client = client;
        shot->owner = owner;
        shot->word_130 = 0;
        shot->word_13C = 0;
        shot->word_140 = 0;
        shot->variant = client != 0 ? client->variant : 1;
        AddScaled(&front, Position(object), Forward(owner), 3.0f);
        width = D_001BF2D4 * 147.0f / 450.0f;
        AddScaled(&end, Position(object), Forward(shot->owner), 147.0f);
        AddScaled(&upper, &front, (Vec3 *)&owner->frame.up, width);
        Sub(&upper_ray, &end, &upper);
        AddScaled(&lower, &front, (Vec3 *)&owner->frame.up, -width);
        Sub(&lower_ray, &end, &lower);
        AddScaled(&right, &front, (Vec3 *)&owner->frame.side, width);
        Sub(&right_ray, &end, &right);
        AddScaled(&left, &front, (Vec3 *)&owner->frame.side, -width);
        Sub(&left_ray, &end, &left);
        shot->range = 150.0f;
        AddScaled(&shot->origin, Position(object), Forward(shot->owner), 1.0f);
        if (func_01F1E8(&shot->range, &hit, &front, Forward(shot->owner), 150.0f, 0x29, 1, shot->owner)
            || func_01F1E8(&shot->range, &hit, &left, &left_ray, 150.0f, 0x29, 1, shot->owner)
            || func_01F1E8(&shot->range, &hit, &upper, &upper_ray, 150.0f, 0x29, 1, shot->owner)
            || func_01F1E8(&shot->range, &hit, &lower, &lower_ray, 150.0f, 0x29, 1, shot->owner)
            || func_01F1E8(&shot->range, &hit, &right, &right_ray, 150.0f, 0x29, 1, shot->owner)) {
            AddScaled(&shot->impact, &front, Forward(shot->owner), shot->range);
            if (hit.type == 2 && hit.object != owner && hit.object->entry != 0) {
                unsigned int key = hit.object->entry->key;

                if (key == 0xD6FAAEB5)
                    shot->target = hit.object;
                else if (key == 0x72453199)
                    shot->target = *hit.object->link;
                if (shot->target != 0 && func_159F28(shot->target)) {
                    func_06F008(object, 1);
                    return 0;
                }
            }
            shot->hit = 1;
        }
        for (i = 0; i < 3; i++) {
            float size = shot->range * 0.25f;

            if (i == 1 && shot->variant)
                func_160A38(size, &shot->beams[1], D_001BF380[3], (Vec3 *)&object->frame.position, &shot->origin, &D_001BF278[i], object);
            else
                func_160A38(size, &shot->beams[i], D_001BF380[i], (Vec3 *)&object->frame.position, &shot->origin, &D_001BF278[i], object);
        }
        shot->active = 1;
    }
    return object;
}
