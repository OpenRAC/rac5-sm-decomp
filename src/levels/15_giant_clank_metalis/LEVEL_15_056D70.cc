/* RAC5 role
 * Symbol: func_056D70
 * Name: FindTargetInFront
 * Kind: descriptive
 * Subsystem: Player / Target selection
 * Confidence: high
 * Behavior: Collects up to 16 objects of one class from the two object grids
 *   inside a box around the player, then keeps the ones in front of the
 *   player: the horizontal distance must be larger than a tenth of the height
 *   difference, the squared distance must not exceed the range that
 *   func_0F4DD0 returns, the direction must lie inside a 45 degree cone and no
 *   geometry may hide the object. Returns the first such object when the
 *   second argument is zero, otherwise the nearest one, or zero when there is
 *   none.
 * Evidence: The class test compares the word at offset 0x24 of the object
 *   information with 0x40E26853, and objects with flag 0x400 are skipped.
 *   func_079960 fills the pointer list D_00177948 from a grid, func_0DF390
 *   builds the box from the player matrix and func_01BBD0 is the geometry
 *   sweep. The class behind the key is not established. The scoped object
 *   without data in the source stands for one slot of the retail frame that no
 *   retail instruction touches.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x056D70, LEVEL_21.REL + 0x056D70; 8
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x056D70 */
extern "C" {
extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
    float z;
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
    int name;
} Info;

typedef struct {
    Matrix matrix;
    Info *info;
    char pad_44[0x20];
    unsigned int flags;
} Object;

typedef struct {
    char pad_00[2];
    unsigned char kind;
    char pad_03;
    Object *object;
} Entry;

typedef struct {
    char pad_00[0x68];
} Grid;

typedef struct {
    float normal[3];
    unsigned int surface;
    const void *object;
    int hit_kind;
    char pad_18[8];
} Contact;

typedef struct {
    char pad_000[0x59C];
    Matrix *body;
    char pad_5A0[4];
    Matrix *head;
} Player;

extern Vec3 D_00163568;
extern Grid D_00177878[2];
extern Entry **D_00177948;

extern Matrix *func_02EE40(Player *player);
extern void func_0DF390(Vec3 *low, Vec3 *high, Vec3 *pos, Vec3 *size, Vec3 *x, Vec3 *y, Vec3 *z);
extern int func_079960(Entry **out, Grid *grid, Vec3 *low, Vec3 *high, int mask, int value);
extern float func_0F4DD0(Object *object);
extern int func_01BBD0(float distance, float *output, Contact *contact, const Vec3 *origin, const Vec3 *direction, unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);

}
static inline float Sqrt(float x)
{
    return sqrtf(x);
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

static inline void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Normalize(Vec3 *d, const Vec3 *a)
{
    float square = LengthSquared(a);
    float length;
    float k;

    if (square < 2.384185791015625e-07f) {
        Copy(d, a);
        return 0.0f;
    }
    length = Sqrt(square);
    k = 1.0f / length;
    Scale(d, a, k);
    return length;
}

/* An object without data: its constructor and destructor have no code. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline Entry **Gather(Matrix *matrix, Vec3 *low, Vec3 *high)
{
    Vec3 size = D_00163568;
    Entry **list;
    Grid *grid;
    Scope scope; /* unused; the retail frame reserves these 4 bytes */

    func_0DF390(low, high, &matrix->pos, &size, &matrix->right, &matrix->up, &matrix->front);
    list = D_00177948;
    grid = D_00177878;
    do {
        list += func_079960(list, grid, low, high, 0x1FFF, 0x1410);
        grid++;
    } while (grid < D_00177878 + 2);
    return list;
}

extern "C" Object *func_056D70(Player *player, int nearest)
{
    Object *objects[16];
    Matrix *matrix;
    Object *best;
    Object *object;
    float best_distance;
    float distance;
    float front;
    float square;
    float flat;
    float rise;
    float length;
    float cosine;
    Entry **entry;
    Entry **end;
    int found;
    unsigned int count;
    unsigned int i;

    best_distance = 0.0f;
    matrix = func_02EE40(player);
    best = 0;
    count = 0;
    {
        Vec3 low;
        Vec3 high;

        found = Gather(matrix, &low, &high) - D_00177948;
    }
    entry = D_00177948;
    end = entry + found;
    for (; entry != end; entry++) {
        if (count < 16 && (*entry)->kind == 5) {
            Object *candidate = (*entry)->object;

            if (candidate->info->name == 0x40E26853 && (candidate->flags & 0x400) == 0)
                objects[count++] = candidate;
        }
    }
    for (i = 0; i < count; i++) {
        Vec3 delta;
        Vec3 origin;
        Vec3 direction;
        Contact contact;
        float hit;

        object = objects[i];
        Sub(&delta, &object->matrix.pos, &matrix->pos);
        front = matrix->front.x * delta.x + matrix->front.z * delta.z;
        if (front < 0.0f)
            continue;
        square = LengthSquared(&delta);
        if (square < 0.0001f)
            continue;
        if (func_0F4DD0(object) < square)
            continue;
        flat = delta.x * delta.x + delta.z * delta.z;
        rise = (object->matrix.pos.y - matrix->pos.y) * 0.1f;
        if (flat < rise * rise)
            continue;
        length = LengthSquared(&matrix->front);
        if (length < 0.0001f)
            continue;
        cosine = Sqrt(flat) * Sqrt(length);
        cosine = front / cosine;
        if (cosine < 0.707106f)
            continue;
        if (player->head != 0)
            Copy(&origin, &player->head->pos);
        else
            Copy(&origin, &player->body->pos);
        Sub(&direction, &object->matrix.pos, &origin);
        if (func_01BBD0(Normalize(&direction, &direction), &hit, &contact, &origin, &direction, 0x868, 0, 0) != 0
            && 0.0f < hit)
            continue;
        if (!nearest)
            return object;
        distance = Sqrt(square);
        if (best == 0 || distance < best_distance) {
            best = object;
            best_distance = distance;
        }
    }
    return best;
}
