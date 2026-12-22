/* RAC5 role
 * Symbol: func_19FBE8
 * Name: SetTinyCarState
 * Kind: inferred
 * Subsystem: Moby / Tiny car
 * Confidence: medium
 * Behavior: Changes the state of the tiny car of the Dreamtime level. State
 *   2 marks it as taken, starts a one second effect and replaces its matrix by
 *   a small scaled one at a fixed position. State 1 clears the mark, restores
 *   the stored forward vector and position, rebuilds the other two axes from
 *   the fixed up vector and sets bit 3 of progress record 0x32. Both states
 *   move the collision node to the grid that fits the new bounds, and the new
 *   state is stored.
 * Evidence: The activate slot of the class Lvl07TinyCar calls it. The matrix
 *   comes from D_0022CAC0 and the position from D_00239E58; two cross products
 *   and one normalization rebuild the axes. func_083F28 computes the bounds,
 *   func_0973F8 inserts the node in a grid and func_027830 is the progress bit
 *   setter. The meaning of state 2 is inferred.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19FBE8; one complete USA placement
 */

/* LEVEL_07.REL:0x19FBE8 */
typedef struct Object Object;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 side;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Variant {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[0x34 - 0x18];
} Variant;

typedef struct Class {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} Class;

typedef struct Link {
    struct Link *next_00;
    char pad_04[0xB];
    unsigned char region_0F;
    Object *owner_10;
    struct Link *previous_14;
} Link;

typedef struct State {
    Link link_00;
    char pad_18[0xC];
    Vec3 forward_24;
    Vec3 position_30;
    char pad_3C[0x88 - 0x3C];
    unsigned char taken_88;
} State;

struct Object {
    Matrix matrix_00;
    Class *class_40;
    unsigned char variant_44;
    unsigned char state_45;
    unsigned char byte_46;
    char pad_47[0x58 - 0x47];
    State *state_58;
    char pad_5C[8];
    int flags_64;
};

typedef struct Grid {
    char bytes[0x68];
} Grid;

extern const Matrix D_0022CAC0;
extern const Vec3 D_0022CB88;
extern const Vec3 D_00239E58;
extern Grid D_00244FF8[];

extern float sqrtf(float x);
extern void func_003970(int time, float strength, int channel);
extern void func_027830(int index, int value, int bit);
extern int func_083F28(void *low, void *high, void *object);
extern void func_0973F8(Grid *grid, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->forward.x = s->forward.x;
    d->forward.y = s->forward.y;
    d->forward.z = s->forward.z;
    d->forward.w = s->forward.w;
    d->side.x = s->side.x;
    d->side.y = s->side.y;
    d->side.z = s->side.z;
    d->side.w = s->side.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->position.x = s->position.x;
    d->position.y = s->position.y;
    d->position.z = s->position.z;
    d->position.w = s->position.w;
}

static inline void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.3841858e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline unsigned int GetFlag(const Object *object, int bit)
{
    return ((unsigned int)object->flags_64 >> bit) & 1;
}

static inline unsigned int GetRegionFlags(const Object *object)
{
    const Variant *variant = &object->class_40->variants_04[object->variant_44];
    unsigned int flags = (object->flags_64 & 0x1420) | 1;

    if (variant->word_0C)
        flags |= 0x80;
    if (variant->word_10)
        flags |= 0x100;
    if (variant->word_14)
        flags |= 0x200;
    if (object->class_40->kind_3F == 1)
        flags |= 0x800;
    if (GetFlag(object, 3))
        flags |= 0x400;
    return flags;
}

static inline int SelectGrid(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void RemoveLink(Link *link)
{
    if (link->previous_14 != 0) {
        link->previous_14->next_00 = link->next_00;
        if (link->next_00 != 0)
            link->next_00->previous_14 = link->previous_14;
        link->previous_14 = 0;
    }
}

static inline void MoveLink(Link *link, Vec4 *low, Vec4 *high, int region, unsigned int flags)
{
    RemoveLink(link);
    link->region_0F = region;
    func_0973F8(&D_00244FF8[region], link, low, high, flags);
}

static inline void UpdateLink(Link *link, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_083F28(&low, &high, link->owner_10))
        MoveLink(link, &low, &high, SelectGrid(high.x - low.x, high.z - low.z), flags);
    else
        RemoveLink(link);
}

void func_19FBE8(Object *object, int next)
{
    State *state = object->state_58;

    switch (next) {
    case 2:
        object->flags_64 |= 0x1000;
        state->taken_88 = 1;
        object->byte_46 = 0;
        func_003970(1000, 1.0f, 3);
        CopyMatrix(&object->matrix_00, &D_0022CAC0);
        Copy((Vec3 *)&object->matrix_00.position, &D_00239E58);
        object->matrix_00.side.x = object->matrix_00.up.y = object->matrix_00.forward.z = 0.05f;
        UpdateLink(&state->link_00, GetRegionFlags(object));
        break;
    case 1:
        object->flags_64 &= ~0x1000;
        state->taken_88 = 0;
        Copy((Vec3 *)&object->matrix_00.forward, &state->forward_24);
        Copy((Vec3 *)&object->matrix_00.position, &state->position_30);
        Cross((Vec3 *)&object->matrix_00.side, &D_0022CB88, (Vec3 *)&object->matrix_00.forward);
        object->matrix_00.side.w = 0.0f;
        Normalize((Vec3 *)&object->matrix_00.side);
        Cross((Vec3 *)&object->matrix_00.up, (Vec3 *)&object->matrix_00.forward, (Vec3 *)&object->matrix_00.side);
        object->matrix_00.up.w = 0.0f;
        UpdateLink(&state->link_00, GetRegionFlags(object));
        func_027830(0x32, 1, 3);
        break;
    }
    object->state_45 = next;
}
