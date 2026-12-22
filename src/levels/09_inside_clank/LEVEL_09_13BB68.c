/* RAC5 role
 * Symbol: func_13BB68
 * Name: ArmorPickup::activate
 * Kind: descriptive
 * Subsystem: Pickups / Armour
 * Confidence: high
 * Behavior: Saves a matrix for displaying the pickup, taken from a linked
 *   object when there is one and from the pickup itself otherwise. When an
 *   anchor object is linked it moves the pickup by the difference between the
 *   anchor and its original placement. It then looks up the armour piece of
 *   the model and returns 0 when the model has none, or -1 when the piece is
 *   already owned or its level is not reached yet. Otherwise it makes the
 *   pickup visible, clears its motion state, scales its axes by 1.5 and
 *   returns 1.
 * Evidence: The class table names this slot ArmorPickup::activate.
 *   func_000870 maps the model kind to one of 28 armour pieces, func_000520 is
 *   queried for that piece, and D_001DDDAC holds the level that is compared.
 *   The reading of the func_000520 result as ownership is inferred from the
 *   failure code.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x13BB68; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x13BB68 */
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
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Part {
    char pad00[0x20];
    int kind;
    char pad24[0x10];
} Part;

typedef struct Model {
    char pad00[4];
    Part *parts;
} Model;

typedef struct Pickup Pickup;

typedef struct Setup {
    char pad00[0x14];
    Pickup *anchor;
    Pickup *display;
    unsigned int level;
} Setup;

typedef struct State {
    char pad00[0x30];
    Matrix matrix;
    Vec3 position;
    float angle;
    float speed;
    float height;
} State;

struct Pickup {
    Matrix matrix;
    Model *model;
    unsigned char part;
    char pad45;
    unsigned char piece;
    char pad47[0xD];
    Setup *setup;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0xE];
    unsigned char near;
    unsigned char far;
};

typedef struct Placement {
    char pad00[0x30];
    Vec4 position;
    char pad40[0x10];
} Placement;

typedef struct Progress {
    char pad00[0x1C78];
    unsigned int level;
} Progress;

extern char *D_001F0894;
extern char D_001F0720[];
extern Progress *D_001DDDAC;

extern Placement *func_017C38(Pickup *anchor);
extern unsigned int func_000870(int kind);
extern int func_000520(int piece);
extern void func_100B88(State *state, char *settings, int count);

static __inline__ int ResolveObject(Pickup **slot)
{
    unsigned int offset = (unsigned int)*slot;
    Pickup *o;

    if (offset == 0)
        return 0;
    o = (Pickup *)(D_001F0894 + offset);
    if (o->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = o;
    return 1;
}

static __inline__ void CopyMatrix(Matrix *to, Matrix *from)
{
    to->forward.x = from->forward.x;
    to->forward.y = from->forward.y;
    to->forward.z = from->forward.z;
    to->forward.w = from->forward.w;
    to->right.x = from->right.x;
    to->right.y = from->right.y;
    to->right.z = from->right.z;
    to->right.w = from->right.w;
    to->up.x = from->up.x;
    to->up.y = from->up.y;
    to->up.z = from->up.z;
    to->up.w = from->up.w;
    to->position.x = from->position.x;
    to->position.y = from->position.y;
    to->position.z = from->position.z;
    to->position.w = from->position.w;
}

static __inline__ void Copy(Vec3 *to, Vec3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Move(Vec3 *p, Vec3 *step)
{
    p->x += step->x;
    p->y += step->y;
    p->z += step->z;
}

static __inline__ void Scale(Vec4 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

int func_13BB68(Pickup *o)
{
    Setup *setup = o->setup;
    State *state = o->state;
    Vec3 step;

    if (ResolveObject(&setup->display))
        CopyMatrix(&state->matrix, &setup->display->matrix);
    else
        CopyMatrix(&state->matrix, &o->matrix);
    if (ResolveObject(&setup->anchor)) {
        Pickup *anchor = setup->anchor;

        Copy(&state->position, (Vec3 *)&anchor->matrix.position);
        Sub(&step, &state->position, (Vec3 *)&func_017C38(anchor)->position);
        Move((Vec3 *)&o->matrix.position, &step);
        o->flags |= 0x20;
    }
    o->piece = func_000870(o->model->parts[o->part].kind);
    if (o->piece == 28)
        return 0;
    if (func_000520(o->piece))
        return -1;
    if (D_001DDDAC->level < setup->level)
        return -1;
    o->near = 40;
    o->far = 40;
    o->flags |= 0x4000;
    state->angle = 0.0f;
    state->speed = 0.0f;
    state->height = 0.0f;
    func_100B88(state, D_001F0720, 2);
    Scale(&o->matrix.right, 1.5f);
    Scale(&o->matrix.up, 1.5f);
    Scale(&o->matrix.forward, 1.5f);
    return 1;
}
