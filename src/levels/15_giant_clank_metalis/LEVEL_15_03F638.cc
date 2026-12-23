/* RAC5 role
 * Symbol: func_03F638
 * Name: FindInteractionTarget
 * Kind: descriptive
 * Subsystem: Player / Interaction
 * Confidence: high
 * Behavior: Looks for an object the player can interact with. It collects
 *   the objects in a box around the player and goes through them. An object of
 *   group 1 in front of the player ends the search with 0. An object of the
 *   first class counts unless its state is 2, when it is in front and less
 *   than 0.25 above or below; one of the second class must also be free or
 *   already used by the player, who then may face away. The last match is
 *   stored in the player record and 1 is returned; without one the result is
 *   0.
 * Evidence: func_079960 fills the list at D_00177948 from the two grids at
 *   D_00177878; the classes are told apart by the keys 0x8EFF9FA6 and
 *   0xF7886906. D_00162C08 is the half size of the box. The names of the two
 *   classes and of group 1 are not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x03F638, LEVEL_21.REL + 0x03F638; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x03F638 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x68];
} Grid;

struct Obj;

typedef struct {
    int unk_00;
    Obj *object_04;
} Item;

typedef struct {
    char pad_00[0x24];
    unsigned int key_24;
    char pad_28[0x3F - 0x28];
    unsigned char group_3F;
} Type;

struct Obj {
    char pad_00[0x20];
    Vec3 forward_20;
    char pad_2C[4];
    Vec3 pos_30;
    char pad_3C[4];
    Type *type_40;
    char pad_44;
    unsigned char state_45;
    char pad_46[0x58 - 0x46];
    Obj **user_58;
    char pad_5C[0x540 - 0x5C];
    Obj *target_540;
};

extern "C" Vec3 D_00162C08;
extern "C" Grid D_00177878[2];
extern "C" Item **D_00177948;

extern "C" float fabsf(float x);
extern "C" int func_079960(Item **out, Grid *grid, Vec3 *low, Vec3 *high, int mask, int value);

static inline void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline int Gather(Vec3 *low, Vec3 *high, int mask, int value)
{
    Item **out = D_00177948;
    Grid *grid = D_00177878;

    do {
        out += func_079960(out, grid, low, high, mask, value);
        grid++;
    } while (grid < D_00177878 + 2);
    return out - D_00177948;
}

/* An object without data whose constructor and destructor do nothing: its address is still formed, which keeps a stack slot. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline int GatherAround(const Vec3 *pos, const Vec3 *extent, int mask, int value)
{
    Vec3 low;
    Vec3 high;
    Scope scope; /* unused; the retail frame reserves these 4 bytes */

    Subtract(&low, pos, extent);
    Add(&high, pos, extent);
    return Gather(&low, &high, mask, value);
}

static inline float Ahead(Vec3 *delta, const Obj *o, const Obj *center)
{
    Subtract(delta, &o->pos_30, &center->pos_30);
    return Dot(delta, &center->forward_20);
}

extern "C" int func_03F638(Obj *center)
{
    int count = GatherAround(&center->pos_30, &D_00162C08, 0x69, 1);
    Item **it = D_00177948;
    Item **end = it + count;
    Obj *found = 0;

    for (; it != end; it++) {
        Obj *o = (*it)->object_04;
        Vec3 delta;

        if (o->type_40->group_3F == 1) {
            if (Ahead(&delta, o, center) > 0.0f)
                return 0;
        }
        if (o->type_40->key_24 == 0x8EFF9FA6) {
            if (o->state_45 != 2) {
                if (Ahead(&delta, o, center) > 0.0f && fabsf(delta.y) < 0.25f)
                    found = o;
            }
        } else if (o->type_40->key_24 == 0xF7886906) {
            Obj *user = *o->user_58;

            if (o->state_45 != 2 && (user == 0 || user == center)) {
                if ((Ahead(&delta, o, center) > 0.0f && fabsf(delta.y) < 0.25f) || user == center)
                    found = o;
            }
        }
    }
    if (found != 0) {
        center->target_540 = found;
        return 1;
    }
    return 0;
}
