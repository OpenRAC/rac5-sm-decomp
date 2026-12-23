/* RAC5 role
 * Symbol: func_1E0988
 * Name: UpdateFallingCrate
 * Kind: descriptive
 * Subsystem: Crate
 * Confidence: high
 * Behavior: Lets a crate fall for one frame. It adds gravity to the falling
 *   speed, moves the crate, stops it on the crate below or at the height of
 *   the ground, refreshes its bounds in the grid and moves the crates stacked
 *   on it by the same distance.
 * Evidence: The speed grows by 0.04 a frame and is added to the height.
 *   func_1278E8 tests a ray from the crate against the box of the crate below,
 *   func_1269B0 turns the half size D_00244380 into a box, and func_098950 and
 *   func_098368 remove and add the link of the crate in a grid of D_00249EF8.
 *   The last loop walks up the stack and stops at the first crate that is not
 *   solid.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1E0988; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1E0988 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Crate Crate;

typedef struct {
    unsigned short slot;
    unsigned char kind;
    unsigned char set;
    Crate *owner;
} Link;

typedef struct {
    unsigned char b00[3];
    unsigned char index;
    Vec3 center;
} Entry;

typedef struct {
    unsigned char state;
    char pad01[7];
} EntryState;

typedef struct {
    char pad00[4];
    Vec3 center;
    char pad10[0xAC];
} Element;

typedef struct {
    char pad00[8];
    Element *elements;
    EntryState *states;
} Holder;

typedef struct {
    char pad00[0x68];
} Grid;

struct Crate {
    Vec3 right;
    char pad0C[4];
    Vec3 up;
    char pad1C[4];
    Vec3 front;
    char pad2C[4];
    Vec3 pos;
    char pad3C[8];
    unsigned char element;
    char pad45[7];
    Entry *entry;
    Holder *holder;
    char pad54[4];
    Link *link;
    char pad5C[4];
    union {
        Crate *crate;
        float height;
    } below;
    int flags;
    Crate *above;
    char pad6C[8];
    float velocity;
    unsigned char state;
};

extern Vec3 D_00244380;
extern Vec3 D_00244400;
extern Grid D_00249EF8[];

extern void func_132058(Vec3 *out, const Crate *crate, const Vec3 *point);
extern void func_1269B0(Vec3 *out, const Vec3 *extent, const Vec3 *first, const Vec3 *second, const Vec3 *third);
extern void func_098950(Grid *grid, unsigned int slot);
extern void func_098368(Grid *grid, Link *link, const Vec3 *min, const Vec3 *max, unsigned int flags);
extern void func_1E0780(Crate *crate);
extern int func_1278E8(float *distance, const Vec3 *from, float reach, float scale, const Vec3 *center, const Vec3 *extent, const Vec3 *right,
                       const Vec3 *up, const Vec3 *front);

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline int IsSolid(const Crate *c)
{
    return (((c->flags & 0x2F) ^ 1) | (c->state & 0x18)) == 0;
}

static inline void Release(Grid *grid, Link *link)
{
    if (link->slot != 0xFFFF) {
        func_098950(grid, link->slot);
        link->slot = 0xFFFF;
    }
}

static inline void Register(Link *link, const Vec3 *min, const Vec3 *max)
{
    Release(&D_00249EF8[link->set], link);
    link->set = 0;
    func_098368(D_00249EF8, link, min, max, 0x181);
}

static inline void RotateExtent(Vec3 *out, const Vec3 *extent, const Vec3 *right, const Vec3 *up, const Vec3 *front)
{
    func_1269B0(out, extent, right, up, front);
}

static inline void GetBounds(const Crate *c, Vec3 *min, Vec3 *max)
{
    Vec3 ext;
    Vec3 ctr;

    RotateExtent(&ext, &D_00244380, &c->right, &c->up, &c->front);
    AddScaled(&ctr, &c->pos, &c->up, -0.5f);
    Sub(min, &ctr, &ext);
    Add(max, &ctr, &ext);
}

static inline void Moved(Crate *c)
{
    Vec3 min;
    Vec3 max;
    Entry *entry = c->entry;
    Holder *holder;
    EntryState *state;

    if (entry == 0)
        return;
    holder = c->holder;
    state = holder->states + entry->index;
    state->state = 2;
    func_132058(&entry->center, c, &holder->elements[c->element].center);
    GetBounds(c, &min, &max);
    Register(c->link, &min, &max);
}

static inline int Touches(const Crate *below, const Vec3 *point, float *distance)
{
    Vec3 top;

    AddScaled(&top, &below->pos, &below->up, 0.5f);
    return func_1278E8(distance, point, 30.0f, 1.0f, &top, &D_00244400, &below->right, &below->up, &below->front);
}

void func_1E0988(Crate *c)
{
    Vec3 bottom;
    float movement;
    float distance;
    Crate *lower;
    Crate *upper;

    c->velocity += -0.040000003f;
    movement = c->velocity;
    c->pos.y += movement;
    AddScaled(&bottom, &c->pos, &c->up, 0.5f);
    if (c->state & 4) {
        if (!IsSolid(c->below.crate))
            func_1E0780(c);
    }
    if (c->state & 4) {
        Crate *below = c->below.crate;

        if ((unsigned char)Touches(below, &bottom, &distance)) {
            if (distance <= 0.5f) {
                float push = 0.5f - distance;

                c->pos.y += push;
                movement += push;
                below->above = c;
                c->state = (c->state | 1) & 0xF9;
            }
        } else {
            c->state &= 0xF9;
        }
    } else {
        if (c->pos.y <= c->below.height) {
            movement += c->below.height - c->pos.y;
            c->pos.y = c->below.height;
            c->state &= 0xFD;
        }
    }
    Moved(c);
    lower = c;
    while ((upper = lower->above) != 0) {
        if (!IsSolid(upper)) {
            lower->above = 0;
            break;
        }
        upper->pos.y += movement;
        if (c->state & 2)
            upper->state |= 0x20;
        else
            upper->state &= 0xDF;
        Moved(upper);
        lower = upper;
    }
}
