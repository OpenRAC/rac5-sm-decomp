/* RAC5 role
 * Symbol: func_18A2D0
 * Name: Lvl3Bomb::update
 * Kind: inferred
 * Subsystem: Gameplay / Traps
 * Confidence: medium
 * Behavior: Per-frame update of the path-following bomb. In state 0 a
 *   leading target runs from path point to path point and the bomb takes its
 *   place; when the position given by func_01A0E0 is within 2 units the bomb
 *   stops and arms. In state 1 it flashes for 0.375 seconds, then plays a
 *   sound, calls func_070FA8 for the burst and damages the player and the
 *   second character when they are within 2 units. In state 2 it waits 1.5
 *   seconds and is removed. As long as it is not exploding, its collision
 *   proxy is refreshed.
 * Evidence: The function is installed as the update callback of the class
 *   named Lvl3Bomb. func_0807B0 is the start of a positional sound, and
 *   func_039E80 and func_01A218 take the amount from the level and difficulty
 *   table D_00232D00. The timers grow by one thirtieth per call. That
 *   func_01A0E0 gives the position of the second character is inferred from
 *   its use together with func_01A218.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x18A2D0; one complete USA placement
 */

/* LEVEL_03.REL:0x18A2D0 */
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
    Vec3 position;
    float w;
} PathPoint;

typedef struct {
    int pad00;
    PathPoint *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    float speed;
    Vec3 target;
    Path *path;
    float blink;
    unsigned char current;
    unsigned char next;
} Settings;

typedef struct {
    char pad00[0xC];
    int a;
    int b;
    int c;
    char pad18[0x1C];
} Shape;

typedef struct {
    char pad00[4];
    Shape *shapes;
    char pad08[0x37];
    unsigned char kind;
} Class;

typedef struct Object Object;

typedef struct Node {
    struct Node *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char is_far;
    Object *owner;
    struct Node **link;
} Node;

typedef struct {
    char pad00[0x68];
} Bucket;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec3 position;
    float w;
    Class *type;
    unsigned char shape;
    unsigned char state;
    char pad46[0xE];
    Settings *settings;
    Node *node;
    char pad5C[8];
    int flags;
    unsigned int color;
    char pad6C[4];
    float timer;
};

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x960 - 0x3C];
    unsigned long flags;
} Player;

typedef struct {
    char pad00[0x14];
    float a, b, c, d;
} Sound;

typedef struct {
    float amount;
    char pad04[0xC];
} Row;

typedef struct {
    char pad00[0x20];
    Row rows[1][4];
} Table;

extern Bucket D_0024A578[];
extern Player D_0024FFC0;
extern int D_002336F0;
extern Table D_00232D00;
extern struct {
    Sound *explosion;
} D_0022118C;
extern char D_003B1A98[];
extern char D_00228130[];

extern float sqrtf(float x);
extern Vec3 *func_01A0E0(void);
extern int func_028170(void);
extern int func_039E80(float amount, int a, int b, Vec3 *at, Vec4 *direction, Object *source);
extern int func_01A218(float amount, float lift, int a, int b, Vec3 *at, Vec4 *direction, Object *source);
extern void func_0DBF08(float f0, float f1, float f2, int a, Vec3 *at, unsigned int color, int d, int e, int f, unsigned int g);
extern void func_0807B0(Object *object, Sound *sound, int e, int f, int g, int h, int i, int j, float a, float b, float c, float d);
extern void func_070FA8(Object *object, char *a, char *b);
extern void func_07C468(Object *object, int mode);
extern int func_081B70(Vec4 *a, Vec4 *b, void *c);
extern void func_0951A0(Bucket *bucket, Node *node, Vec4 *a, Vec4 *b, unsigned int flags);

static __inline__ void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void SetLength(Vec3 *v, float wanted)
{
    float square = LengthSquared(v);
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = wanted / sqrtf(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ int IsFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Node *node)
{
    if (node->link) {
        *node->link = node->next;
        if (node->next)
            node->next->link = node->link;
        node->link = 0;
    }
}

static __inline__ void Relink(Node *node, Vec4 *low, int far, Vec4 *high, unsigned int flags)
{
    Unlink(node);
    node->is_far = far;
    func_0951A0(&D_0024A578[far], node, low, high, flags);
}

static __inline__ void UpdateProxy(Object *object)
{
    Shape *shape;
    Node *node;
    Vec4 low;
    Vec4 high;
    unsigned int flags;
    unsigned int base;

    shape = &object->type->shapes[object->shape];
    base = object->flags & 0x1420;
    flags = base | 1;
    if (shape->a != 0)
        flags = base | 0x81;
    if (shape->b != 0)
        flags |= 0x100;
    if (shape->c != 0)
        flags |= 0x200;
    if (object->type->kind == 1)
        flags |= 0x800;
    if (((unsigned int)object->flags >> 3) & 1)
        flags |= 0x400;
    node = object->node;
    if (func_081B70(&low, &high, node->owner) != 0) {
        Relink(node, &low, IsFar(&low, &high), &high, flags);
    } else {
        Unlink(node);
    }
}

static __inline__ void FollowPath(Object *object, Settings *settings)
{
    PathPoint *point = &settings->path->points[settings->next];
    Vec3 offset;
    Vec3 step;
    Vec3 to_player;

    Sub(&offset, &settings->target, &point->position);
    if (LengthSquared(&offset) <= 0.10000000149011612f) {
        settings->next++;
        if (settings->next >= settings->path->count)
            settings->next = 0;
        point = &settings->path->points[settings->next];
    }
    Sub(&offset, &settings->target, &object->position);
    if (LengthSquared(&offset) <= 1.0f) {
        Sub(&step, &point->position, &settings->target);
        SetLength(&step, settings->speed * 2.0f);
        Add(&settings->target, &settings->target, &step);
    }
    Sub(&step, &settings->target, &object->position);
    Add(&object->position, &object->position, &step);
    Sub(&to_player, func_01A0E0(), &object->position);
    if (LengthSquared(&to_player) <= 4.0f) {
        object->timer = 0.0f;
        Copy(&settings->target, &object->position);
        object->state = 1;
        settings->blink = 0.0f;
    }
}

static __inline__ void DamagePlayers(Object *object)
{
    Player *player = &D_0024FFC0;
    Vec3 offset;

    Sub(&offset, &player->position, &object->position);
    if (LengthSquared(&offset) <= 4.0f)
        func_039E80(D_00232D00.rows[D_002336F0 - 1][func_028170()].amount, 0, 0, &object->position, &object->forward, object);
    if (!(player->flags & 0x40000000000)) {
        Sub(&offset, func_01A0E0(), &object->position);
        if (LengthSquared(&offset) <= 4.0f)
            func_01A218(D_00232D00.rows[D_002336F0 - 1][func_028170()].amount, 0.0f, 0, 0, &object->position, &object->forward, object);
    }
}

static __inline__ void PlaySound(Object *object, Sound *sound)
{
    if (sound)
        func_0807B0(object, sound, 0, 0, 0, 0, 0, 1, sound->a, sound->b, sound->c, sound->d);
}

static __inline__ void ShowPulse(Vec3 *at)
{
    func_0DBF08(1.5f, 0.0f, 0.30000001192092896f, 0, at, 0xCC0000FF, 0, 7, 0, 0xFFFFFFFF);
}

void func_18A2D0(Object *object)
{
    Settings *settings = object->settings;

    if (object->state == 0) {
        FollowPath(object, settings);
    } else if (object->state == 1) {
        object->timer += 0.03333333507180214f;
        settings->blink += 0.03333333507180214f;
        if (settings->blink >= 0.30000001192092896f) {
            ShowPulse(&object->position);
            settings->blink = 0.0f;
        }
        if (settings->blink >= 0.20000000298023224f) {
            object->color = 0xFF0000FF;
            object->flags |= 0x40;
        } else {
            object->flags &= ~0x40;
        }
        if (object->timer >= 0.375f) {
            object->state = 2;
            object->flags |= 0x428;
            object->timer = 0.0f;
            PlaySound(object, D_0022118C.explosion);
            func_070FA8(object, D_003B1A98, D_00228130);
            DamagePlayers(object);
            return;
        }
    } else if (object->state == 2) {
        object->timer += 0.03333333507180214f;
        if (object->timer >= 1.5f) {
            func_07C468(object, 1);
            return;
        }
    }
    UpdateProxy(object);
}
