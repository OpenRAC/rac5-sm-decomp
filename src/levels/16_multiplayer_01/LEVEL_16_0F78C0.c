/* RAC5 role
 * Symbol: func_0F78C0
 * Name: CollectNodeContactsBySide
 * Kind: descriptive
 * Subsystem: Collision / Contacts
 * Confidence: high
 * Behavior: Moves a sphere into the space of a placed collision node,
 *   rejects it against the bounding box of the node, then tests every shape
 *   whose flags do not meet the skip mask. For each hit it turns the vector
 *   from the sphere center to the surface point into the given rotation, picks
 *   one of six axis directions from its largest component and keeps the
 *   shortest vector and its squared length in that contact slot.
 * Evidence: func_0F1988 returns the surface point of one shape near the
 *   sphere, func_103A98 multiplies the node matrix by the rotation and
 *   func_104310 applies the result to the offset. The six slots of 16 bytes
 *   hold a vector and a squared length. The meaning of the shape flags is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0F78C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0F78C0 */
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
    Vec3 forward;
    float w2;
    Vec3 position;
    float w3;
} Matrix4;

typedef struct {
    float m[3][3];
} Matrix3;

typedef struct {
    char pad_00[0x48];
    unsigned short flags;
    char pad_4A[2];
} Shape;

typedef struct {
    char pad_00[4];
    int count;
    Vec3 *vertices;
    Shape *shapes;
    char pad_10[0x24];
    Vec3 min;
    Vec3 max;
} Node;

typedef struct {
    Vec3 push;
    float length_sq;
} Contact;

extern float sqrtf(float x);
extern void func_103A98(Matrix3 *out, const Matrix4 *matrix, const Matrix3 *rotation);
extern int func_0F1988(Vec3 *out, Shape *shape, Vec3 *vertices, const Vec3 *center, float radius);
extern void func_104310(Vec3 *out, const Matrix3 *matrix, const Vec3 *in);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline int DirectionOf(const Vec3 *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;
    float size_x = __builtin_fabsf(x);
    float size_y = __builtin_fabsf(y);
    float size_z = __builtin_fabsf(z);

    if (size_y <= size_x && size_z <= size_x)
        return x < 0.0f ? 0 : 1;
    if (size_z <= size_y)
        return y < 0.0f ? 2 : 3;
    return z < 0.0f ? 4 : 5;
}

void func_0F78C0(Contact *contacts, const Matrix3 *rotation, float radius, const Vec3 *center,
                 Node *node, const Matrix4 *matrix, unsigned int skip_flags)
{
    Vec3 delta;
    Vec3 local;
    Matrix3 to_world;
    Vec3 surface;
    Vec3 offset;
    Vec3 push;
    float scale;
    float inverse;
    Shape *shape;
    Shape *end;
    Vec3 *vertices;

    scale = Sqrt(Dot(&matrix->right, &matrix->right));
    inverse = 1.0f / scale;
    Sub(&delta, center, &matrix->position);
    radius *= inverse;
    inverse *= inverse;
    local.x = Dot(&delta, &matrix->right) * inverse;
    local.y = Dot(&delta, &matrix->up) * inverse;
    local.z = Dot(&delta, &matrix->forward) * inverse;
    if (local.x + radius < node->min.x
        || local.y + radius < node->min.y
        || local.z + radius < node->min.z
        || node->max.x < local.x - radius
        || node->max.y < local.y - radius
        || node->max.z < local.z - radius)
        return;
    func_103A98(&to_world, matrix, rotation);
    shape = node->shapes;
    end = shape + node->count;
    vertices = node->vertices;
    for (; shape != end; shape++) {
        if (shape->flags & skip_flags)
            continue;
        if (func_0F1988(&surface, shape, vertices, &local, radius)) {
            float length_sq;
            Contact *contact;

            Sub(&offset, &surface, &local);
            func_104310(&push, &to_world, &offset);
            contact = &contacts[DirectionOf(&push)];
            length_sq = Dot(&push, &push);
            if (length_sq < contact->length_sq) {
                contact->push = push;
                contact->length_sq = length_sq;
            }
        }
    }
}
