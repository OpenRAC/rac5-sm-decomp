/* RAC5 role
 * Symbol: func_18E310
 * Name: BlockHitWithShield
 * Kind: descriptive
 * Subsystem: Player / Shield gadget
 * Confidence: medium
 * Behavior: Decides whether the player's shield stops an incoming hit. Only
 *   hit kinds 1, 3 and 13 can be stopped. It builds the shield frame, scales
 *   it to the first ring of the current upgrade level, and intersects the line
 *   of the hit with a unit sphere in that frame. When the impact point lies in
 *   front of the player within the model's angle it adds one impact effect
 *   there, may throw off a spark and halve the chance of the next one, stores
 *   the point in D_00250180 and returns 4. In every other case it returns -1.
 * Evidence: func_024BF0 is asked for gadget slot 11 and its record gives the
 *   upgrade level that selects the 0x250-byte model D_003AB928, whose rings
 *   are drawn by an accepted function of the same module. func_1FA220 adds
 *   effect records with a position and two axes, and func_1E2468 starts
 *   something at a position with a direction. Two parameters are never read,
 *   and the names of the hit kinds are still unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x18E310; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x18E310 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Frame;

typedef struct {
    int data;
    unsigned int color;
    Vec3 position;
    Vec3 size;
} Ring;

typedef struct {
    char pad_000[0x224];
    float facing;
    Ring *rings;
    int count;
    char state[0x20];
} Model;

typedef struct {
    char pad_000[0xB8];
    Frame frame;
    char pad_0E8[0x180];
    float spark_chance;
} Shield;

typedef struct {
    char pad_00[0x58];
    Shield *shield;
} Gadget;

typedef struct {
    char pad_000[0xF8];
    int upgraded;
    char pad_0FC[0x4A8];
    Gadget *gadget;
} Player;

typedef struct {
    char pad_00[0x3C];
    int level;
    char pad_40[0xD];
    unsigned char sparks;
} GadgetRecord;

typedef struct {
    char pad_00[0x50];
    char sparks[0x38];
    int impacts;
} Effects;

typedef struct {
    int kind;
} Hit;

extern Model D_003AB928[];
extern Effects D_003AC408;
extern Vec3 D_00250180;

extern int rand(void);
extern float fabsf(float x);
extern float sqrtf(float x);
extern GadgetRecord *func_024BF0(int slot, int upgraded);
extern void *func_03B948(void);
extern void func_04E3E8(Vec3 *out, Player *player);
extern int func_06B888(Player *player);
extern void func_124CB8(Vec3 *out, Vec3 *axis, float cosine, float angle);
extern void func_124E78(Vec3 *u, Vec3 *v, Vec3 *axis);
extern void func_126F70(Frame *out, void *matrix);
extern void func_128FE8(Vec3 *out, Frame *frame, Vec3 *v);
extern void func_129C20(Vec3 *out, Frame *frame, Vec3 *v, int flag);
extern void func_129F50(Vec3 *out, Frame *frame, Vec3 *v, int flag);
extern void func_12BB30(Frame *out, void *unused, Frame *frame, float x, float y, float z);
extern void func_12C0B8(int flag, Frame *frame, float x, float y, float z);
extern void func_1E2468(char *owner, Vec3 *position, Vec3 *direction);
extern void func_1FA220(int handle, char *state, Vec3 *position, Vec3 *u, Vec3 *v, int count, float start, float step);

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ unsigned char CanBlock(int kind)
{
    switch (kind) {
    case 1:
    case 3:
    case 13:
        return 1;
    }
    return 0;
}

static __inline__ void Translate(Frame *out, Frame *in, Vec3 *offset)
{
    func_12BB30(out, 0, in, offset->x, offset->y, offset->z);
}

static __inline__ void ScaleFrame(Frame *frame, Vec3 *size)
{
    func_12C0B8(0, frame, size->x, size->y, size->z);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(Vec3 *v)
{
    float square;

    square = Dot(v, v);
    return Sqrt(square);
}

static __inline__ void Subtract(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *d, float k, Vec3 *s)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static __inline__ void AddScaled(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ unsigned char Normalize(Vec3 *d, Vec3 *s)
{
    float square;
    float length;
    float inverse;

    square = Dot(s, s);
    if (square < 2.3841858e-07f)
        return 0;
    length = Sqrt(square);
    inverse = 1.0f / length;
    Scale(d, inverse, s);
    return 1;
}

static __inline__ void Direction(Vec3 *d, Vec3 *s)
{
    float length;
    float inverse;

    length = Length(s);
    inverse = 1.0f / length;
    Scale(d, inverse, s);
}

static __inline__ float NextRandom(float seed)
{
    float quotient;

    quotient = (float)(int)(seed * 7.826379260222893e-06f);
    return fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

static __inline__ void Scatter(Vec3 *d, Vec3 *axis, float seed)
{
    float cosine;
    float angle;

    seed = NextRandom(seed);
    cosine = seed * 4.656612873077393e-10f * 0.00999999f + -1.0f;
    seed = NextRandom(seed);
    angle = seed * 2.925836239953128e-09f - 3.1415927410125732f;
    func_124CB8(d, axis, cosine, angle);
}

int func_18E310(Player *player, int unused, Hit *hit, int unused2, Vec3 *point, Vec3 *direction)
{
    Frame frame;
    Vec3 size;
    Vec3 eye;
    Vec3 axis;
    Vec3 local_point;
    Vec3 local_axis;
    Vec3 local_hit;
    Vec3 position;
    Vec3 offset;
    Vec3 toward;
    Vec3 u;
    Vec3 v;
    Shield *shield;
    GadgetRecord *record;
    Model *model;
    Ring *ring;
    unsigned char valid;
    float along;
    float square;
    float distance;
    float seed;

    shield = player->gadget->shield;
    record = func_024BF0(11, player->upgraded);
    model = &D_003AB928[Min(record->level, 3)];
    if (!CanBlock(hit->kind))
        return -1;
    ring = model->rings;
    if (func_06B888(player) != 0)
        func_126F70(&frame, func_03B948());
    else
        Translate(&frame, &shield->frame, &ring->position);
    size.x = ring->size.x;
    size.y = 1.0f;
    size.z = ring->size.z;
    ScaleFrame(&frame, &size);
    if (point == 0)
        return -1;
    func_04E3E8(&eye, player);
    if (direction != 0) {
        valid = Normalize(&axis, direction);
        if (!valid)
            return -1;
    } else {
        Subtract(&axis, &eye, point);
        valid = Normalize(&axis, &axis);
        if (!valid)
            return -1;
    }
    func_129F50(&local_point, &frame, point, 0);
    func_129C20(&local_axis, &frame, &axis, 0);
    Direction(&local_axis, &local_axis);
    along = Dot(&local_point, &local_axis);
    square = along * along + 1.0f - Dot(&local_point, &local_point);
    if (square < 0.0f)
        return -1;
    distance = -Sqrt(square) - along;
    AddScaled(&local_hit, &local_point, &local_axis, distance);
    func_128FE8(&position, &frame, &local_hit);
    Subtract(&offset, &position, &eye);
    Direction(&toward, &offset);
    if (!(Dot(&toward, &shield->frame.forward) < model->facing)) {
        func_124E78(&u, &v, &axis);
        func_1FA220(D_003AC408.impacts, model->state, &position, &u, &v, 1, 0.0f, 0.0f);
        if (record->sparks != 0) {
            seed = (float)rand();
            if (seed * 4.656612873077393e-10f < shield->spark_chance) {
                Vec3 spark;

                Scatter(&spark, &axis, seed);
                func_1E2468(D_003AC408.sparks, &position, &spark);
                shield->spark_chance *= 0.5f;
            }
        }
        D_00250180 = position;
        return 4;
    }
    return -1;
}
