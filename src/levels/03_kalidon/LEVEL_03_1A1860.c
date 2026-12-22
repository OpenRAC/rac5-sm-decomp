/* RAC5 role
 * Symbol: func_1A1860
 * Name: AlignPartBetweenPoints
 * Kind: descriptive
 * Subsystem: Actors / Attachments
 * Confidence: high
 * Behavior: Moves two points of the mount record from the object's space
 *   into world space, then builds the matrix of the selected part from them.
 *   The first row points from the first to the second point, the third row is
 *   the unit cross product with the vector at D_00230D88, or with the object's
 *   forward vector when the first row is nearly vertical, and the second row
 *   completes the axes. The part is placed at the first point, moved by -0.82
 *   along the second row and by 1 along the first.
 * Evidence: func_124060 is the accepted VEC_MulMat4Vec3, and D_00230D88 is
 *   used as a fixed reference direction. Which attachment the part belongs to
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A1860; one complete USA placement
 */

/* LEVEL_03.REL:0x1A1860 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Matrix {
    Vec3 forward_00;
    float pad_0C;
    Vec3 up_10;
    float pad_1C;
    Vec3 right_20;
    float pad_2C;
    Vec3 position_30;
    float pad_3C;
} Matrix;

typedef struct Mount {
    char pad_00[0x20];
    Vec3 start_20;
    float pad_2C;
    Vec3 end_30;
    char pad_3C[0x9C - 0x3C];
    unsigned char selected_9C;
    char pad_9D[0xB8 - 0x9D];
    Matrix *parts_B8[1];
} Mount;

typedef struct Object {
    Vec3 right_00;
    float pad_0C;
    Vec3 up_10;
    float pad_1C;
    Vec3 forward_20;
    float pad_2C;
    Vec3 position_30;
    char pad_3C[0x54 - 0x3C];
    Mount *mount_54;
} Object;

extern Vec3 D_00230D88;
extern void func_124060(Vec3 *out, Object *object, Vec3 *in);
extern float sqrtf(float x);

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(Vec3 *out, Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        float scale = 1.0f / sqrtf(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void UnitCross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    Cross(out, a, b);
    Normalize(out);
}

void func_1A1860(Object *object)
{
    Mount *mount = object->mount_54;
    Matrix *part;
    Vec3 offset;

    func_124060(&mount->start_20, object, &mount->start_20);
    func_124060(&mount->end_30, object, &mount->end_30);
    part = mount->parts_B8[mount->selected_9C];
    Copy(&part->position_30, &mount->start_20);
    Subtract(&part->forward_00, &mount->end_30, &mount->start_20);
    Normalize(&part->forward_00);
    if (part->forward_00.y <= 0.9f)
        UnitCross(&part->right_20, &D_00230D88, &part->forward_00);
    else
        UnitCross(&part->right_20, &object->forward_20, &part->forward_00);
    Cross(&part->up_10, &part->right_20, &part->forward_00);
    Scale(&offset, &part->up_10, -0.82f);
    Add(&part->position_30, &part->position_30, &offset);
    Add(&part->position_30, &part->position_30, &part->forward_00);
}
