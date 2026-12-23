/* RAC5 role
 * Symbol: func_047478
 * Name: CollectTargets
 * Kind: descriptive
 * Subsystem: Player / Target selection
 * Confidence: high
 * Behavior: Fills a list with at most sixteen objects that a player can aim
 *   at and returns how many there are. Objects come from a box around the
 *   view, must be hostile, in front of the player, inside the range and inside
 *   a cone, and can also be tested with a line. The list is sorted by angle
 *   and distance, players come before other objects, and the lower of two
 *   nearly equal targets wins. When the list is not empty the unit direction
 *   from the origin to the first target is stored.
 * Evidence: func_0870C8 gathers objects from the grids D_001CF6F8,
 *   func_1442D8 and func_037C18 decide whether an object may be attacked,
 *   func_0F1AF0 tests a line, and func_0473E8 inserts an object into the list
 *   together with its score in D_001DC808 and its class flag in D_001DC848.
 *   The names of the settings are taken from their use. One local vector and
 *   the scoped object without data are unused: the retail frame reserves two
 *   16-byte slots that no retail instruction touches.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x047478; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x047478 */
typedef struct {
    union {
        struct {
            float x;
            float y;
            float z;
        };
        float e[3];
    };
} Vec3;

typedef struct {
    Vec3 right;
    float w0;
    Vec3 up;
    float w1;
    Vec3 front;
    float w2;
    Vec3 pos;
    float w3;
} Matrix;

typedef struct {
    char pad_00[0x24];
    unsigned int name;
    char pad_28[0x17];
    unsigned char team_kind;
} Info;

typedef struct {
    Matrix matrix;
    Info *info;
    char pad_44[0x14];
    int **owner;
    char pad_5C[8];
    unsigned int flags;
} Object;

typedef struct {
    char pad_00[4];
    Object *object;
} Entry;

typedef struct {
    char pad_00[0x68];
} Grid;

typedef struct {
    Vec3 low;
    float pad_0C;
    Vec3 high;
    float pad_1C;
} Box;

typedef struct {
    Vec3 to;
    Vec3 from;
    Vec3 delta;
} Line;

typedef struct {
    float width;
    float cosine;
    float narrow_radius;
    float narrow_cosine;
    float back;
    char pad_14[8];
    unsigned char always;
    unsigned char prefer_lower;
    unsigned char check_line;
    unsigned char prefer_players;
    unsigned char use_cone;
} Settings;

typedef struct {
    char pad_00[0xC];
    unsigned short flags;
} Collider;

typedef struct {
    char pad_000[0xF4];
    int index;
    char pad_0F8[0x4AC];
    void *team;
    char pad_5A8[0x3B8];
    unsigned long buttons;
    unsigned long state;
    char pad_970[0x660];
    Collider collider;
} Player;

extern "C" {
extern Grid D_001CF6F8[2];
extern Entry **D_001CF7C8;
extern float D_001DC808[16];
extern unsigned char D_001DC848[16];

extern float acosf(float x);
extern float fabsf(float x);
extern float sqrtf(float x);
extern int func_01A3D8(Object **out, int capacity, Vec3 *center, int all_of, int any_of, int none_of, int a, float range);
extern int func_037C18(int *actor, void *team);
extern void func_0473E8(Object *object, int player, int index, Object **targets, int count, float score);
extern void func_073A28(Object *object, Vec3 *out, int a, int b);
extern int func_0870C8(Entry **out, Grid *grid, Vec3 *low, Vec3 *high, int mask, int value);
extern int func_0F1AF0(Line *line, int *hit);
extern void func_0FB000(Vec3 *low, Vec3 *high, Vec3 *origin, Vec3 *direction, float length, float radius);
extern void func_0FB230(Vec3 *low, Vec3 *high, Vec3 *pos, Vec3 *size, Vec3 *x, Vec3 *y, Vec3 *z);
extern int func_1442D8(Object *object, int index);

int func_047478(Player *player, int limit, Object **targets, Vec3 *direction, Matrix *matrix, Vec3 *origin, int narrow, const Settings *settings, float range);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float AtMost(float x, float high)
{
    if (high < x)
        x = high;
    return x;
}

static inline const int &Smaller(const int &a, const int &b)
{
    return a < b ? a : b;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float FlatDot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->z * b->z;
}

/* An object without data: its constructor and destructor have no code. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline Vec3 MakeSize(const Settings *settings, float range)
{
    Vec3 v = { 0, 0, range };

    v.x = settings->width * range;
    v.y = range * 0.7f;
    return v;
}

static inline bool IsKind(const Info *info, int kind)
{
    return info->team_kind == kind;
}

static inline void Hide(Collider *collider)
{
    collider->flags |= 8;
}

static inline void Show(Collider *collider)
{
    collider->flags &= ~8;
}

static inline int LacksBit(int set, int bit)
{
    return ((set >> bit) ^ 1) & 1;
}

static inline bool IsClose(float a, float b, float limit)
{
    return fabsf(a - b) <= limit;
}

static inline void SetFromCone(Box *box, Vec3 *start, Vec3 *front, float length, float radius)
{
    func_0FB000(&box->low, &box->high, start, front, length, radius);
}

static inline void SetFromSize(Box *box, Vec3 *start, Vec3 *size, Matrix *matrix)
{
    func_0FB230(&box->low, &box->high, start, size, &matrix->right, &matrix->up, &matrix->front);
}

static inline int Gather(Box *box)
{
    Entry **list = D_001CF7C8;

    for (unsigned int i = 0; i < 2; i++)
        list += func_0870C8(list, &D_001CF6F8[i], &box->low, &box->high, 0x429, 1);
    return list - D_001CF7C8;
}

int func_047478(Player *player, int limit, Object **targets, Vec3 *direction, Matrix *matrix, Vec3 *origin, int narrow, const Settings *settings, float range)
{
    for (unsigned int k = 0; k < limit; k++)
        targets[k] = 0;
    limit = Smaller(limit, 16);
    if ((player->buttons & (0x8000UL << 22)) == 0 && !settings->always)
        return 0;
    if (player->state & 0x20)
        return 0;
    Hide(&player->collider);
    float cosine_limit = narrow ? settings->narrow_cosine : settings->cosine;
    range += settings->back;
    float range_squared = range * range;
    Vec3 start;
    AddScaled(&start, &matrix->pos, &matrix->front, -settings->back);
    int found = 0;
    if (settings->prefer_players) {
        Object *objects[16];
        int count = func_01A3D8(objects, 16, origin, 0x529, 0x101, 2, 1, range + 1.0f);

        for (int i = 0; i < count; i++) {
            Object *object = objects[i];

            if (object->info->name == 0xC7358C6B && !func_037C18(*object->owner, player->team))
                continue;
            if (func_1442D8(object, player->index - 1))
                found = 1;
        }
    }
    Box box;
    if (narrow || settings->use_cone) {
        SetFromCone(&box, &start, &matrix->front, range, settings->narrow_radius * range);
    } else {
        Vec3 size;
        size = MakeSize(settings, range);

        SetFromSize(&box, &start, &size, matrix);
    }
    Vec3 delta;
    Vec3 spare; /* unused; the retail frame reserves these 16 bytes */
    Vec3 aim;
    Scope scope; /* unused; the retail frame reserves this slot (16 bytes with its padding) */
    int entries = Gather(&box);
    Entry **entry = D_001CF7C8;
    Entry **end = entry + entries;
    for (; entry != end; entry++) {
        Object *object = (*entry)->object;

        if (object->flags & 0x408)
            continue;
        Info *info = object->info;
        if (LacksBit(0x26, info->team_kind))
            continue;
        if (info->name == 0xC7358C6B && !func_037C18(*object->owner, player->team))
            continue;
        if (!func_1442D8(object, player->index - 1))
            continue;
        Sub(&delta, &object->matrix.pos, &matrix->pos);
        if (Dot(&matrix->front, &delta) < 0.0f)
            continue;
        float square = FlatDot(&delta, &delta);
        if (range_squared < square)
            continue;
        if (square < 0.01f)
            continue;
        if (settings->check_line) {
            Line line;
            int hit;

            func_073A28(object, &line.to, 0, 0);
            Copy(&line.from, origin);
            Sub(&line.delta, &line.from, &line.to);
            if (func_0F1AF0(&line, &hit) != -1)
                continue;
        }
        Vec3 aside;
        float cosine;
        Sub(&aside, &object->matrix.pos, &start);
        if (narrow) {
            float along = Dot(&matrix->front, &aside);

            if (along < 0.0f)
                continue;
            float length = Dot(&aside, &aside);
            if (length < 0.0001f)
                continue;
            cosine = along / Sqrt(length);
        } else {
            float along = matrix->front.x * aside.x + matrix->front.z * aside.z;

            if (along < 0.0f)
                continue;
            float length = FlatDot(&aside, &aside);
            if (length < 0.0001f)
                continue;
            float front = FlatDot(&matrix->front, &matrix->front);
            if (front < 0.0001f)
                continue;
            cosine = along / (Sqrt(length) * Sqrt(front));
        }
        if (cosine < cosine_limit)
            continue;
        int is_player = IsKind(info, 1);
        if (settings->prefer_players && !is_player && found)
            continue;
        float score = fabsf(acosf(AtMost(cosine, 1.0f))) * 57.29578f + Sqrt(square) * 1.75f;
        for (int i = 0; i < limit; i++) {
            if (targets[i] == 0) {
                targets[i] = object;
                D_001DC848[i] = is_player;
                D_001DC808[i] = score;
                goto next;
            }
            if (D_001DC848[i]) {
                if (!is_player)
                    goto next;
            } else if (is_player) {
                targets[i] = object;
                D_001DC848[i] = is_player;
                D_001DC808[i] = score;
                for (int k = i + 1; k < limit; k++)
                    targets[k] = 0;
                goto next;
            }
            if (object->matrix.pos.y < targets[i]->matrix.pos.y && (IsClose(score, D_001DC808[i], 0.01f) || settings->prefer_lower)) {
                func_0473E8(object, is_player, i, targets, limit, score);
                goto next;
            }
            if (score < D_001DC808[i]) {
                func_0473E8(object, is_player, i, targets, limit, score);
                goto next;
            }
        }
    next:;
    }
    Show(&player->collider);
    if (targets[0] != 0) {
        func_073A28(targets[0], &aim, 0, 0);
        Sub(&aim, &aim, origin);
        float square = Dot(&aim, &aim);
        if (!(square < 2.384185791015625e-07f))
            Scale(direction, &aim, 1.0f / Sqrt(square));
        for (int i = 1; i < limit; i++) {
            if (targets[i] == 0)
                return i;
        }
        return limit;
    }
    return 0;
}
