/* RAC5 role
 * Symbol: func_170578
 * Name: MoveAttachedCollisionBox
 * Kind: descriptive
 * Subsystem: Collision / Spatial grid
 * Confidence: medium
 * Behavior: Moves the collision box of a node that is attached to another
 *   object. It adds the position of the owner to the two corners of the box,
 *   builds the kind bits from the flags, the material and the class of the
 *   owner, takes the old entry out of its grid when one is held and adds the
 *   box to the grid the node asks for.
 * Evidence: func_085E58 is the accepted grid insertion with two corners and
 *   a kind value that writes the entry handle, and func_086440 the matching
 *   removal. The handle 0xFFFF means that no entry is held. The meaning of the
 *   single kind bits is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x170578; 19 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x170578 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char bytes[0x68];
} Grid;

typedef struct {
    char pad_00[0xC];
    int solid;
    int word_10;
    int word_14;
    char pad_18[0x1C];
} Material;

typedef struct {
    char pad_00[4];
    Material *materials;
    char pad_08[0x37];
    unsigned char kind;
} Class;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Class *type;
    unsigned char material;
    char pad_45[0x1F];
    unsigned int flags;
} Owner;

typedef struct {
    unsigned short handle;
    char pad_02;
    unsigned char grid;
    Owner *owner;
    Vec3 low;
    Vec3 high;
    unsigned char wanted_grid;
    char pad_21;
    unsigned short extra;
} Node;

typedef struct {
    char pad_00[0x58];
    Node *node;
} Object;

extern Grid D_001DE3F8[];

extern void func_086440(Grid *grid, unsigned int index);
extern void func_085E58(Grid *grid, unsigned short *handle, const Vec3 *low, const Vec3 *high, unsigned int kind);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ unsigned int GetKind(const Owner *owner)
{
    unsigned int kept = owner->flags & 0x1420;
    Material *material = &owner->type->materials[owner->material];
    unsigned int open = kept | 1;
    unsigned int kind = open | 0x80;

    if (material->solid == 0)
        kind = open;
    if (material->word_10 != 0)
        kind |= 0x100;
    if (material->word_14 != 0)
        kind |= 0x200;
    if (owner->type->kind == 1)
        kind |= 0x800;
    if (((owner->flags >> 3) & 1) != 0)
        kind |= 0x400;
    return kind;
}

static __inline__ void Remove(Grid *grid, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_086440(grid, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ void Move(Node *node, unsigned int grid, const Vec3 *low, const Vec3 *high, unsigned int kind)
{
    Remove(&D_001DE3F8[node->grid], &node->handle);
    node->grid = grid;
    func_085E58(&D_001DE3F8[grid], &node->handle, low, high, kind);
}

void func_170578(Object *object)
{
    Node *node = object->node;
    Owner *owner = node->owner;
    Vec3 low;
    Vec3 high;

    Add(&low, &node->low, &owner->position);
    Add(&high, &node->high, &owner->position);
    Move(node, node->wanted_grid, &low, &high, GetKind(owner) | node->extra);
}
