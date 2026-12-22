/* RAC5 role
 * Symbol: func_144920
 * Name: SpawnDirectedEffect
 * Kind: descriptive
 * Subsystem: Effects / Spawning
 * Confidence: high
 * Behavior: Builds a frame from a direction and a point: the side axis is
 *   the unit cross product of the up vector and the direction, the up axis is
 *   the cross product of the direction and that side, and the point is the
 *   position. It creates an object of class 0x2D8FDB11 with this frame, starts
 *   the sound of D_003A70C4 on it when that sound is loaded, stores the owner
 *   and a time value of 20 in the object state and returns the object. It
 *   returns 0 when the class is missing or no object can be created.
 * Evidence: The class table D_0021B090 is searched by key and func_07E6D8
 *   creates the object; D_0022CB88 holds (0, 1, 0). Both callers in
 *   LEVEL_01:0x13C060 pass a bone matrix and their own object as owner. The
 *   name of the class is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x144920; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x144920 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 side;
    int side_w;
    Vec3 up;
    int up_w;
    Vec3 forward;
    int forward_w;
    Vec3 position;
    float position_w;
} Frame;

typedef struct {
    char pad_00[0x24];
    unsigned int key;
    char pad_28[0x1C];
} Def;

typedef struct {
    char pad_00[0x34];
    Def *defs;
    unsigned int count;
} Table;

typedef struct {
    char pad_00[8];
    void *owner;
    float time;
} State;

typedef struct {
    char pad_00[0x58];
    State *state;
} Obj;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_range;
    float far_range;
} Sound;

extern Vec3 D_0022CB88;
extern Table *D_0021B090;
extern Sound *D_003A70C4;

extern float sqrtf(float x);
extern Obj *func_07E6D8(Def *def, int argument, Frame *frame, int flags);
extern void func_082B38(Obj *obj, Sound *sound, float a, float b, float c, float d, int e, int f, int g, int h, int i, int j);

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 2.3841858e-7f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ Def *FindDef(unsigned int key)
{
    Table *table = D_0021B090;
    unsigned int i;

    for (i = 0; i < table->count; i++)
        if (table->defs[i].key == key)
            return &table->defs[i];
    return 0;
}

static __inline__ Obj *Spawn(unsigned int key, Frame *frame)
{
    Def *def = FindDef(key);

    if (!def)
        return 0;
    return func_07E6D8(def, 0, frame, 0xFF);
}

Obj *func_144920(const Vec3 *dir, const Vec3 *at, void *owner)
{
    Frame m;
    Frame *mp;
    Obj *o;
    State *state;

    Copy3(&m.forward, dir);
    Copy3(&m.position, at);
    mp = &m;
    Cross(&mp->side, &D_0022CB88, &mp->forward);
    mp->side_w = 0;
    Normalize(&mp->side);
    Cross(&mp->up, &mp->forward, &mp->side);
    mp->up_w = 0;
    m.position_w = 1.0f;
    m.side_w = 0;
    m.up_w = 0;
    m.forward_w = 0;
    o = Spawn(0x2D8FDB11, &m);
    if (o == 0)
        return 0;
    if (D_003A70C4 != 0)
        func_082B38(o, D_003A70C4, D_003A70C4->volume, D_003A70C4->pitch, D_003A70C4->near_range, D_003A70C4->far_range, 0, 0, 0, 0, 0, 1);
    state = o->state;
    state->owner = owner;
    state->time = 20.0f;
    return o;
}
