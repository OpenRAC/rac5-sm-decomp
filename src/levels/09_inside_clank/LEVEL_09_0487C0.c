/* RAC5 role
 * Symbol: func_0487C0
 * Name: FindTargets
 * Kind: descriptive
 * Subsystem: Player / Targeting
 * Confidence: high
 * Behavior: Fills a list with the objects the player can aim at, at most
 *   sixteen. It collects the objects around a cone or box in front of the
 *   view, drops those behind it, out of range, hidden or outside the allowed
 *   angle, and rates the rest by angle and distance. Enemies come before other
 *   objects, better scores before worse ones and lower objects before higher
 *   ones of about the same score. It writes the direction to the first target
 *   and returns the number of targets.
 * Evidence: func_0921F8 collects from the two pools, func_10ACB8 tests the
 *   line of sight, func_048730 inserts into the list and its two side tables
 *   D_00220348 (scores) and D_00220388 (enemy marks). The score is the angle
 *   in degrees plus 1.75 times the flat distance.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0487C0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0487C0 */
typedef struct Object Object;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    float pad0C;
    Vec3 up;
    float pad1C;
    Vec3 forward;
    float pad2C;
    Vec3 position;
    float pad3C;
} Matrix;

typedef struct {
    char pad00[0x3F];
    unsigned char kind;
} Class;

struct Object {
    Matrix matrix;
    Class *type;
    char pad44[0x20];
    unsigned int flags;
};

typedef struct {
    char pad00[0xC];
    unsigned short flags;
} Node;

typedef struct {
    char pad000[0x960];
    unsigned long abilities;
    unsigned long state;
    char pad970[0x660];
    Node node;
} Player;

typedef struct {
    float width;
    float cosine;
    float radius;
    float strict_cosine;
    float back;
    char pad14[8];
    unsigned char always;
    unsigned char lower_first;
    unsigned char check_sight;
    unsigned char check_near;
    unsigned char round;
} Settings;

typedef struct {
    unsigned short id;
    unsigned char kind;
    unsigned char pool;
    Object *owner;
} Proxy;

typedef struct {
    char data[0x68];
} Pool;

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 direction;
} Segment;

typedef struct {
    unsigned char on;
} Flag;

extern Pool D_00216E78[2];
extern Proxy **D_00216F48;
extern float D_00220348[];
extern unsigned char D_00220388[];

extern float sqrtf(float x);
extern float acosf(float x);
extern void *memset(void *p, int value, unsigned int size);
extern int func_01B7D8(void **out, int max, const Vec3 *position, int include, int exclude, int kinds, int shape, float radius);
extern void func_048730(Object *object, int enemy, int index, Object **targets, int count, float score);
extern void func_07D230(Object *object, Vec3 *out, int follow, int drift);
extern int func_0921F8(Proxy **list, Pool *pool, Vec3 *low, Vec3 *high, int mask, int value);
extern int func_10ACB8(const Segment *segment, float *distance);
extern void func_114870(Vec3 *low, Vec3 *high, const Vec3 *center, const Vec3 *direction, float length, float radius);
extern void func_114AA0(Vec3 *low, Vec3 *high, const Vec3 *center, const Vec3 *size, const Vec3 *right, const Vec3 *up, const Vec3 *forward);

static __inline__ int *MinInt(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float FlatSquare(const Vec3 *v)
{
    return v->x * v->x + v->z * v->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void SetVector(Vec3 *v, float x, float y, float z)
{
    *v = (Vec3) { x, y, z };
}

static __inline__ Vec3 GetSize(const Settings *settings, float range)
{
    Vec3 size;

    memset(&size, 0, sizeof(size));
    SetVector(&size, settings->width * range, range * 0.7f, range);
    return size;
}

static __inline__ int Collect(Vec3 *low, Vec3 *high, int mask, int value)
{
    Proxy **list = D_00216F48;
    unsigned int i;

    for (i = 0; i < 2; i++)
        list += func_0921F8(list, &D_00216E78[i], low, high, mask, value);
    return list - D_00216F48;
}

static __inline__ Flag IsNear(float a, float b, float limit)
{
    Flag near;

    near.on = __builtin_fabsf(a - b) <= limit;
    return near;
}

static __inline__ int CountNear(const Vec3 *eye, float range)
{
    void *found[24];

    return func_01B7D8(found, 16, eye, 0x529, 0x101, 2, 1, range);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ConeBounds(Vec3 *low, Vec3 *high, const Vec3 *origin, const Vec3 *direction, float length, float radius)
{
    func_114870(low, high, origin, direction, length, radius);
}

static __inline__ void SetFlags(Node *node, unsigned int flags)
{
    node->flags |= flags;
}

static __inline__ void ClearFlags(Node *node, unsigned int flags)
{
    node->flags &= ~flags;
}

unsigned int func_0487C0(Player *player, int max, Object **targets, Vec3 *direction, const Matrix *view, const Vec3 *eye, int strict,
                         const Settings *settings, float range)
{
    Vec3 origin;
    float limit;
    float range_squared;
    int crowded;
    unsigned int i;

    for (i = 0; i < max; i++)
        targets[i] = 0;
    {
        int most = 16;

        max = *MinInt(&max, &most);
    }
    if (!(player->abilities & 0x2000000000UL) && !settings->always)
        return 0;
    if (player->state & 0x20)
        return 0;
    SetFlags(&player->node, 8);
    limit = strict ? settings->strict_cosine : settings->cosine;
    AddScaled(&origin, &view->position, &view->forward, -settings->back);
    range += settings->back;
    range_squared = range * range;
    crowded = 0;
    if (settings->check_near) {
        int count = CountNear(eye, range + 1.0f);
        int k;

        for (k = 0; k < count; k++)
            crowded = 1;
    }
    {
        Vec3 low;
        Vec3 high;
        Vec3 delta;
        Vec3 size;
        Proxy **list;
        Proxy **end;
        int count;

        if (strict || settings->round) {
            ConeBounds(&low, &high, &origin, &view->forward, range, settings->radius * range);
        } else {
            size = GetSize(settings, range);
            delta = size;
            func_114AA0(&low, &high, &origin, &delta, &view->right, &view->up, &view->forward);
        }
        count = Collect(&low, &high, 0x429, 1);
        list = D_00216F48;
        end = list + count;
        for (; list != end; list++) {
            Object *object = (*list)->owner;
            Class *type;
            Segment segment;
            float distance;
            float flat_squared;
            float cosine;
            float angle;
            float reach;
            float score;
            int enemy;
            int ignored;
            int j;

            if (object->flags & 0x408)
                continue;
            type = object->type;
            ignored = ((0x26 >> type->kind) & 1) == 0;
            if (ignored)
                continue;
            Subtract(&delta, &object->matrix.position, &view->position);
            if (Dot(&view->forward, &delta) < 0.0f)
                continue;
            flat_squared = FlatSquare(&delta);
            if (flat_squared > range_squared)
                continue;
            if (flat_squared < 0.01f)
                continue;
            if (settings->check_sight) {
                func_07D230(object, &segment.start, 0, 0);
                Copy(&segment.end, eye);
                Subtract(&segment.direction, &segment.end, &segment.start);
                if (func_10ACB8(&segment, &distance) != -1)
                    continue;
            }
            Subtract(&segment.start, &object->matrix.position, &origin);
            if (strict) {
                float along = Dot(&view->forward, &segment.start);
                float squared;

                if (along < 0.0f)
                    continue;
                squared = Dot(&segment.start, &segment.start);
                if (squared < 0.0001f)
                    continue;
                cosine = along / sqrtf(squared);
            } else {
                float along = view->forward.x * segment.start.x + view->forward.z * segment.start.z;
                float squared;
                float forward_squared;

                if (along < 0.0f)
                    continue;
                squared = FlatSquare(&segment.start);
                if (squared < 0.0001f)
                    continue;
                forward_squared = FlatSquare(&view->forward);
                if (forward_squared < 0.0001f)
                    continue;
                cosine = along / (sqrtf(squared) * sqrtf(forward_squared));
            }
            if (cosine < limit)
                continue;
            enemy = type->kind == 1;
            if (settings->check_near && !enemy && crowded)
                continue;
            if (cosine > 1.0f)
                cosine = 1.0f;
            angle = acosf(cosine);
            reach = sqrtf(flat_squared);
            score = __builtin_fabsf(angle) * 57.29578f + reach * 1.75f;
            for (j = 0; j < max; j++) {
                int k;

                if (targets[j] == 0) {
                    targets[j] = object;
                    D_00220388[j] = enemy;
                    D_00220348[j] = score;
                    goto next;
                }
                if (D_00220388[j]) {
                    if (!enemy)
                        goto next;
                } else if (enemy) {
                    targets[j] = object;
                    D_00220388[j] = enemy;
                    D_00220348[j] = score;
                    for (k = j + 1; k < max; k++)
                        targets[k] = 0;
                    goto next;
                }
                if (object->matrix.position.y < targets[j]->matrix.position.y
                    && (IsNear(score, D_00220348[j], 0.01f).on || settings->lower_first)) {
                    func_048730(object, enemy, j, targets, max, score);
                    goto next;
                }
                if (score < D_00220348[j]) {
                    func_048730(object, enemy, j, targets, max, score);
                    goto next;
                }
            }
        next:;
        }
        ClearFlags(&player->node, 8);
        if (targets[0] != 0) {
            Vec3 offset;
            float squared;
            int j;

            func_07D230(targets[0], &offset, 0, 0);
            offset.x -= eye->x;
            offset.y -= eye->y;
            offset.z -= eye->z;
            squared = Dot(&offset, &offset);
            if (!(squared < 2.3841858e-07f)) {
                float scale = 1.0f / sqrtf(squared);

                direction->x = scale * offset.x;
                direction->y = scale * offset.y;
                direction->z = scale * offset.z;
            }
            for (j = 1; j < max; j++) {
                if (targets[j] == 0)
                    return j;
            }
            return max;
        }
    }
    return 0;
}
