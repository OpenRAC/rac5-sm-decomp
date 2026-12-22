/* RAC5 role
 * Symbol: func_16CE48
 * Name: SeparateBots
 * Kind: descriptive
 * Subsystem: Gadgets / Clank bots
 * Confidence: medium
 * Behavior: Pushes two objects of a list apart until they are the given
 *   distance from each other, half of the way each, and puts them back on the
 *   ground. If they stand on the same spot the facing of the first one gives
 *   the direction. Then it corrects their headings: an object that moves
 *   toward the other gets the direction away from it added to its average
 *   heading. When neither moves toward the other, one or both get this
 *   correction, depending on which of the movements has a zero x or z part.
 * Evidence: The movements are normalized first; func_034730 reports the new
 *   position to the path record, func_014C20 samples the ground height and
 *   func_16E4B0 adds a direction to the running average of an entry. The exact
 *   caller tests all pairs of spheres of the bot list.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16CE48; one complete USA placement
 */

/* LEVEL_02.REL:0x16CE48 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x20];
    Vec4 forward_20;
    Vec4 pos_30;
} Obj;

typedef struct {
    char pad_00[0x2C];
    unsigned char kind_2C;
} Path;

typedef struct {
    Obj *object_00;
    Path *path_04;
} Walker;

typedef struct {
    Walker *walker_00;
    char pad_04[0x2C - 0x04];
} Entry;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int func_014C20(Vec4 *pos, void *out, int flags, float height);
extern int func_034730(Path *path, Vec4 *pos, int kind);
extern void func_16E4B0(Entry *entry, float x, float z);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Subtract(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec4 *d, const Vec4 *v, float k)
{
    d->x += v->x * k;
    d->y += v->y * k;
    d->z += v->z * k;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.3841858e-07f)
        return 0.0f;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ long IsZero(float x)
{
    unsigned char zero = fabsf(x) <= 1e-05f;

    return zero;
}

void func_16CE48(Entry *entries, unsigned int first, unsigned int second, Vec4 *first_dir, Vec4 *second_dir, float distance)
{
    Vec4 delta;
    Walker *a = entries[first].walker_00;
    Walker *b = entries[second].walker_00;
    Obj *left = a->object_00;
    Obj *right = b->object_00;
    int apart = 1;
    float length;

    Normalize(first_dir);
    Normalize(second_dir);
    Subtract(&delta, &right->pos_30, &left->pos_30);
    length = Normalize(&delta);
    distance -= length;
    if (length == 0.0f)
        Copy4(&delta, &left->forward_20);
    AddScaled(&left->pos_30, &delta, distance * -0.5f);
    func_034730(a->path_04, &left->pos_30, a->path_04->kind_2C);
    AddScaled(&right->pos_30, &delta, distance * 0.5f);
    func_034730(b->path_04, &right->pos_30, b->path_04->kind_2C);
    if (Dot(first_dir, &delta) > 0.0f) {
        func_16E4B0(&entries[first], -delta.x, -delta.z);
        apart = 0;
    }
    if (Dot(second_dir, &delta) < 0.0f) {
        func_16E4B0(&entries[second], delta.x, delta.z);
        apart = 0;
    }
    if (apart) {
        if (!IsZero(first_dir->x) && !IsZero(first_dir->z)) {
            func_16E4B0(&entries[second], delta.x, delta.z);
        } else if (!IsZero(second_dir->x) && !IsZero(second_dir->z)) {
            func_16E4B0(&entries[first], -delta.x, -delta.z);
        } else {
            func_16E4B0(&entries[first], -delta.x, -delta.z);
            func_16E4B0(&entries[second], delta.x, delta.z);
        }
    }
    func_014C20(&left->pos_30, 0, 0, 0.2f);
    func_014C20(&right->pos_30, 0, 0, 0.2f);
}
