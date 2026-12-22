/* RAC5 role
 * Symbol: func_163710
 * Name: TestHazardContact
 * Kind: descriptive
 * Subsystem: Level object / Hazard
 * Confidence: medium
 * Behavior: Returns -1 when the object has no group. When it has a region,
 *   it probes the segment from 0.375 units behind to 0.375 units ahead of it
 *   and, if something is hit, calls that object's handler with the amount from
 *   a level and difficulty table. Otherwise it compares the squared distance
 *   to the player's position raised by 1.0 with 0.4 and calls func_039E80 when
 *   close. If a player flag bit is clear it repeats the test with the point
 *   given by func_01A0B0 and calls func_01A218. Without a hit it returns 0
 *   when the stored range is ordered and -1 when it is empty.
 * Evidence: D_0024FFC0 is the player object that func_039F10 and func_039E80
 *   also use, func_01A218 forwards to the handler of the second global object,
 *   and the table D_00232D00 is indexed by level and difficulty from
 *   D_002336F0 and func_028170. That the call applies damage is inferred.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x163710; one complete USA placement
 */

/* LEVEL_03.REL:0x163710 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    unsigned int low;
    int high;
} Pair;

typedef struct Object Object;

typedef struct {
    char pad_00[0x20];
    int (*fn)(Object *self, int a, int b, Vec3 *at, Vec4 *direction, Object *source, float amount);
} Handler;

typedef struct {
    int pad_00;
    int group;
    float low;
    float high;
    int region;
} Config;

struct Object {
    char pad_00[0x20];
    Vec3 forward;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[4];
    Handler *handler;
    char pad_44[0x10];
    Config *config;
};

typedef struct {
    float amount;
    char pad_04[0xC];
} Row;

typedef struct {
    char pad_00[0x20];
    Row rows[1][4];
} Table;

extern Object D_0024FFC0;
extern int D_002336F0;
extern Table D_00232D00;

extern int func_028170(void);
extern Object *func_16A388(int region, int group, Vec4 *from, Vec4 *to);
extern void func_039E80(long long, long long, long long, long long, long long);
extern Pair func_039F10(void);
extern void func_01A0B0(Vec4 *v);
extern int func_01A218(float amount, float lift, int a, int b, Vec3 *at, Vec4 *direction, Object *source);

static __inline__ void AddScaled3(Vec4 *r, Vec3 *a, Vec3 *b, float k)
{
    float y = a->y;
    float z = a->z;

    r->x = a->x + b->x * k;
    y += b->y * k;
    r->y = y;
    z += b->z * k;
    r->z = z;
}

static __inline__ void Difference(Vec4 *r, Vec4 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    r->x = x;
    r->y = y;
    r->z = z;
}

static __inline__ void Raise(Vec4 *r, Vec3 *a, float up)
{
    float x = a->x;
    float y = a->y;
    float z = a->z;

    y += up;
    r->x = x;
    r->z = z;
    r->w = 1.0f;
    r->y = y;
}

static __inline__ float LengthSquared(Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

int func_163710(Object *o)
{
    Config *c = o->config;
    Vec4 from;
    Vec4 to;
    Object *player;
    Vec3 *position;
    Object *hit;

    if (c->group == 0)
        return -1;
    position = &o->position;
    if (c->region) {
        AddScaled3(&from, position, &o->forward, -0.375f);
        AddScaled3(&to, position, &o->forward, 0.375f);
        hit = func_16A388(c->region, c->group, &from, &to);
        if (hit)
            return hit->handler->fn(hit, 1, 1, position, 0, o, D_00232D00.rows[D_002336F0 - 1][func_028170()].amount);
    }
    player = &D_0024FFC0;
    Raise(&from, &player->position, 1.0f);
    Difference(&to, &from, &o->position);
    if (LengthSquared(&to) < 0.4f)
        return ((int (*)(float amount, int a, int b, Vec3 *at, Vec4 *direction, Object *source))func_039E80)(1.0f, 1, 1, &o->position, &to, o);
    if (!(func_039F10().low & 0x400)) {
        func_01A0B0(&from);
        from.y += 1.0f;
        Difference(&to, &from, &o->position);
        if (LengthSquared(&to) < 0.4f)
            return func_01A218(D_00232D00.rows[D_002336F0 - 1][func_028170()].amount, 0.0f, 1, 1, &o->position, &to, o);
    }
    if (c->high >= c->low)
        return 0;
    return -1;
}
