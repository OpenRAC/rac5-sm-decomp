/* RAC5 role
 * Symbol: func_17F418
 * Name: UpdateHeartPiece
 * Kind: recovered
 * Subsystem: Level script / Clank heart
 * Confidence: high
 * Behavior: Update method of a piece of the heart in the Inside Clank level.
 *   In mode 2 it blends the whole pose from the stored matrix D_0037E298 to
 *   that of the heart over fifteen steps, then stops its sound, sets flag 0x10
 *   and enters mode 4; in mode 1 it blends the rotation only and enters mode
 *   5. In mode 3 it falls with a growing speed until func_01EBC0 finds the
 *   ground, is pushed out to 9.9 units from the point D_0020C188 when it lands
 *   closer than that, and its collision proxy is filed again.
 * Evidence: The class callback Lvl09HeartPiece::update points here.
 *   func_07D5B8 stops a sound handle, func_07E810 and func_091CC8 are the box
 *   query and the proxy insert, and D_001F24B0 holds the gravity and the probe
 *   radius of the fall.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x17F418; one complete USA placement
 */

/* LEVEL_09.REL:0x17F418 */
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
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Piece Piece;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[8];
    unsigned short mask;
    char pad0E;
    unsigned char grid;
    Piece *owner;
    struct Proxy **link;
} Proxy;

typedef struct {
    char pad00[0x20];
    float fall;
    Proxy proxy;
    char *sound;
} State;

typedef struct {
    Piece *heart;
} Setup;

struct Piece {
    Matrix matrix;
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[0xE];
    Setup *setup;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float time;
};

typedef struct {
    char pad00[0x68];
} Grid;

typedef struct {
    float unk00;
    float radius;
    char pad08[8];
    float gravity;
} FallTuning;

extern FallTuning D_001F24B0;
extern Vec4 D_0020C188;
extern Grid D_00216E78[];
extern Matrix D_0037E298;

extern float sqrtf(float x);
extern int func_01EBC0(Vec4 *hit, Vec4 *normal, const Vec4 *from, unsigned int include, unsigned int exclude, float radius);
extern void func_07D5B8(char *sound);
extern int func_07E810(Vec4 *low, Vec4 *high, Piece *piece);
extern void func_091CC8(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

static inline float Mix(const float *a, const float *b, float t)
{
    return (*b - *a) * t + *a;
}

static inline void Lerp(Vec4 *out, const Vec4 *a, const Vec4 *b, float t)
{
    out->x = Mix(&a->x, &b->x, t);
    out->y = Mix(&a->y, &b->y, t);
    out->z = Mix(&a->z, &b->z, t);
}

static inline float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Normalize(Vec4 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (length < 2.384185791015625e-07f)
        return;
    length = Sqrt(length);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void Unlink(Proxy *p)
{
    if (p->link != 0) {
        *p->link = p->next;
        if (p->next != 0)
            p->next->link = p->link;
        p->link = 0;
    }
}

static inline int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void Link(Proxy *p, Vec4 *low, Vec4 *high, int grid, unsigned int flags)
{
    Unlink(p);
    p->grid = grid;
    func_091CC8(&D_00216E78[grid], p, low, high, flags);
}

static inline unsigned int ProxyFlags(Piece *o)
{
    unsigned int bits;
    Part *part;

    part = &o->model->parts[o->part];
    bits = (o->flags & 0x1420) | 1;
    if (part->w0C != 0)
        bits |= 0x80;
    if (part->w10 != 0)
        bits |= 0x100;
    if (part->w14 != 0)
        bits |= 0x200;
    if (o->model->kind == 1)
        bits |= 0x800;
    if ((o->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static inline void UpdateProxy(Proxy *p, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07E810(&low, &high, p->owner))
        Link(p, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(p);
}

static inline void SetMask(Proxy *p, unsigned int bits)
{
    p->mask |= bits;
}

static inline void ClearMask(Proxy *p, unsigned int bits)
{
    p->mask &= ~bits;
}

static inline void Turn(Piece *piece, const Piece *heart)
{
    Lerp(&piece->matrix.forward, &D_0037E298.forward, &heart->matrix.forward, piece->time);
    Lerp(&piece->matrix.right, &D_0037E298.right, &heart->matrix.right, piece->time);
    Lerp(&piece->matrix.up, &D_0037E298.up, &heart->matrix.up, piece->time);
}

static inline void Move(Piece *piece, const Piece *heart)
{
    Lerp(&piece->matrix.position, &D_0037E298.position, &heart->matrix.position, piece->time);
}

void func_17F418(Piece *piece)
{
    Setup *setup = piece->setup;
    State *state = piece->state;
    Piece *heart;

    if (piece->mode == 2) {
        piece->time += 0.06666667014360428f;
        if (piece->time > 1.0f) {
            if (state->sound != 0) {
                func_07D5B8(state->sound);
                state->sound = 0;
            }
            piece->flags |= 0x10;
            piece->mode = 4;
            piece->time = 1.0f;
        }
        heart = setup->heart;
        Turn(piece, heart);
        Move(piece, heart);
    }
    if (piece->mode == 1) {
        piece->time += 0.06666667014360428f;
        if (piece->time > 1.0f) {
            piece->mode = 5;
            piece->time = 1.0f;
        }
        Turn(piece, setup->heart);
    } else if (piece->mode == 3) {
        Vec4 hit;
        Vec4 normal;

        state->fall += D_001F24B0.gravity;
        piece->matrix.position.y += state->fall;
        SetMask(&state->proxy, 8);
        if (func_01EBC0(&hit, &normal, &piece->matrix.position, 0x228, 0x200, D_001F24B0.radius)) {
            if (DistanceSquared(&D_0020C188, &hit) < 98.00999450683594f) {
                Vec4 away;

                Sub(&away, &hit, &D_0020C188);
                Normalize(&away);
                AddScaled(&piece->matrix.position, &D_0020C188, &away, 9.899999618530273f);
            } else {
                Copy(&piece->matrix.position, &hit);
            }
            piece->mode = 0;
        }
        ClearMask(&state->proxy, 8);
        UpdateProxy(&state->proxy, ProxyFlags(piece));
    }
}
