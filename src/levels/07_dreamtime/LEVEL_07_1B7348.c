/* RAC5 role
 * Symbol: func_1B7348
 * Name: PlaceAttachedObject
 * Kind: descriptive
 * Subsystem: Actors / Collision
 * Confidence: high
 * Behavior: Sets the object's position to the sum of the attachment's anchor
 *   and offset vectors and builds a collision mask from the object flags and
 *   from fields of the current model part. When func_083F28 returns bounds for
 *   the attached shape, the attachment is unlinked from its old list and
 *   registered in grid 0, or in grid 1 when the bounds are wider or deeper
 *   than 8 units. Without bounds it is only unlinked.
 * Evidence: func_0973F8 receives one of the 0x68-byte grids at D_00244FF8,
 *   the list node, both bounds and the mask. The meaning of the individual
 *   mask bits is still unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1B7348; one complete USA placement
 */

/* LEVEL_07.REL:0x1B7348 */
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

typedef struct ModelPart {
    char pad_00[0xC];
    int shape_0C;
    int shape_10;
    int shape_14;
    char pad_18[0x34 - 0x18];
} ModelPart;

typedef struct Model {
    char pad_00[4];
    ModelPart *parts_04;
    char pad_08[0x3F - 0x08];
    unsigned char kind_3F;
} Model;

typedef struct Attachment {
    struct Attachment *next_00;
    char pad_04[0xF - 0x04];
    unsigned char grid_0F;
    void *shape_10;
    struct Attachment *prev_14;
    Vec3 anchor_18;
    Vec3 offset_24;
} Attachment;

typedef struct Object {
    char pad_00[0x30];
    Vec3 position_30;
    char pad_3C[4];
    Model *model_40;
    unsigned char part_44;
    char pad_45[0x58 - 0x45];
    Attachment *attachment_58;
    char pad_5C[0x64 - 0x5C];
    unsigned int flags_64;
} Object;

typedef struct Grid {
    char pad_00[0x68];
} Grid;

extern Grid D_00244FF8[];
extern int func_083F28(Vec4 *low, Vec4 *high, void *shape);
extern void func_0973F8(Grid *grid, Attachment *attachment, Vec4 *low, Vec4 *high, unsigned int mask);

static __inline__ void Add3(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ unsigned int CollisionMask(Object *object)
{
    Model *model = object->model_40;
    ModelPart *part = &model->parts_04[object->part_44];
    unsigned int base = object->flags_64 & 0x1420;
    unsigned int plain = base | 1;
    unsigned int shaped = base | 0x81;
    unsigned int mask;

    if (part->shape_0C != 0)
        mask = shaped;
    else
        mask = plain;
    if (part->shape_10 != 0)
        mask |= 0x100;
    if (part->shape_14 != 0)
        mask |= 0x200;
    if (model->kind_3F == 1)
        mask |= 0x800;
    if ((object->flags_64 >> 3) & 1)
        mask |= 0x400;
    return mask;
}

static __inline__ void Unlink(Attachment *node)
{
    if (node->prev_14 != 0) {
        node->prev_14->next_00 = node->next_00;
        if (node->next_00 != 0)
            node->next_00->prev_14 = node->prev_14;
        node->prev_14 = 0;
    }
}

static __inline__ int IsWide(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Register(Attachment *node, Vec4 *low, Vec4 *high, unsigned int mask, int grid)
{
    Unlink(node);
    node->grid_0F = grid;
    func_0973F8(&D_00244FF8[grid], node, low, high, mask);
}

void func_1B7348(Object *object)
{
    Attachment *node = object->attachment_58;
    Vec4 low;
    Vec4 high;
    unsigned int mask;

    Add3(&object->position_30, &node->anchor_18, &node->offset_24);
    mask = CollisionMask(object) | 0x3800;
    if (func_083F28(&low, &high, node->shape_10))
        Register(node, &low, &high, mask, IsWide(&low, &high));
    else
        Unlink(node);
}
