/* RAC5 role
 * Symbol: func_01E75698
 * Name: SpiralSphere_UpdateAndTesselate
 * Kind: descriptive
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Writes the vertices of a trail that winds over an ellipsoid from
 *   one pole to the other. For every recorded item it turns a rotation by a
 *   fixed step, places a point on the ellipsoid at the height of the item, and
 *   writes two vertices on both sides of the path, turned toward the camera
 *   and colored with the trail color. The first and the last vertex are
 *   transparent. It returns the number of vertices written, or 0 when the list
 *   is empty or fewer than four vertices fit.
 * Evidence: The registration function
 *   SpiralSphere_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode
 *   passes this address as the update function with a particle size of 20
 *   bytes. RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii
 *   finds the first item, VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1
 *   multiplies the rotation by the frame and by a matrix of the three radii,
 *   and VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3 transforms the point. The
 *   group fields are the ones that
 *   SpiralSphere_Start__FP12Spiral_GroupPC4VEC3T1UifT1i fills. The name
 *   follows the registration; the original name is not known.
 * Scope: SCUS_976.15, BOOT 0x01E75698, one placement
 */

/* USA boot 0x01E75698, 2912 bytes. */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

struct Matrix3 {
    union {
        struct {
            Vec3 right, up, forward;
        };
        float m[3][3];
    };
};

typedef struct {
    float s;
    float t;
    float q;
    float pad_0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    int unk00;
    float along;
    char pad08[0xC];
} Item;

typedef struct Node {
    struct Node *previous;
    struct Node *next;
    Item *items;
    unsigned short first;
    unsigned short count;
} Node;

typedef struct {
    Node list;
    int unk10;
    const Vec3 *start;
    const Vec3 *center;
    float turn;
    float wave;
    float width;
    unsigned int color;
    const Vec3 *radii;
    int unk30;
    int dense;
} Trail;

typedef struct {
    char pad00[0x60];
    Vec3 forward;
} Camera;

typedef struct {
    Camera *camera;
} View;

typedef struct {
    Node *node;
    Item *item;
} Position;

extern const Vec3 G_UpVector;

extern "C" {
extern float cosf(float angle);
extern float sqrtf(float x);
extern void *memset(void *p, int value, unsigned int size);
extern int RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(Position *output, Node *head, int stride, int float_offset);
extern void VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(Matrix3 *out, const Matrix3 *a, const Matrix3 *b);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(Vec3 *out, const Matrix3 *m, const Vec3 *v);
int func_01E75698(Vertex *vertices, int room, Trail *trail, View *view);
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = Dot(v, v);
    float scale;

    if (!(square < 2.384185791015625e-07f)) {
        scale = 1.0f / sqrtf(square);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

static __inline__ void SetTexture(Vertex *vertex, float s, float t)
{
    vertex->s = s;
    vertex->t = t;
    vertex->q = 1.0f;
}

static __inline__ float Lerp(const float &a, const float &b, float t)
{
    return (b - a) * t + a;
}

int func_01E75698(Vertex *vertices, int room, Trail *trail, View *view)
{
    Position at;
    Matrix3 basis;
    Vertex *vertex;
    Vertex *limit;
    Node *node;
    Item *item;
    unsigned int color;
    float view_x, view_y, view_z;
    float turn_sine, turn_cosine;
    float turn_step_sine, turn_step_cosine;
    float wave_sine, wave_cosine;
    float wave_step_sine, wave_step_cosine;
    float right_x, right_y, right_z;

    if (!RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(&at, &trail->list, sizeof(Item), 0))
        return 0;
    node = at.node;
    item = at.item;
    limit = vertices + (room - 1);
    if (room < 4)
        return 0;
    view_x = view->camera->forward.x;
    view_y = view->camera->forward.y;
    view_z = view->camera->forward.z;
    color = trail->color;
    Subtract(&basis.forward, trail->center, trail->start);
    Normalize(&basis.forward);
    Copy(&basis.up, &G_UpVector);
    Cross(&basis.right, &basis.up, &basis.forward);
    Matrix3 scale = { { {
        { trail->radii->x, 0.0f, 0.0f },
        { 0.0f, trail->radii->y, 0.0f },
        { 0.0f, 0.0f, trail->radii->z }
    } } };

    vertex = vertices;
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
        vertex->s = 0.0f;
        vertex->t = 0.0f;
        vertex->q = 1.0f;
        vertex->r = 0.0f;
        vertex->g = 0.0f;
        vertex->b = 0.0f;
        vertex->a = 0.0f;
        vertex->x = trail->start->x;
        vertex->y = trail->start->y;
        vertex->z = trail->start->z;
        vertex->w = 1.0f;
    } while (0);
    vertex++;
    Vec3 previous;
    float turn_step = 0.3926991f;
    float wave_step = 0.1308997f;

    Copy(&previous, trail->start);
    if (trail->dense) {
        turn_step = 0.19634955f;
        wave_step = 0.5235988f;
    }
    SinCos(trail->turn, &turn_sine, &turn_cosine);
    SinCos(turn_step, &turn_step_sine, &turn_step_cosine);
    SinCos(trail->wave, &wave_sine, &wave_cosine);
    SinCos(wave_step, &wave_step_sine, &wave_step_cosine);
    right_z = right_x = right_y = 0.0f;
    for (;;) {
        int count = node->count;
        int left = (limit - vertex) / 2;
        Item *end;

        if (left < count)
            count = left;
        end = item + count;
        while (item != end) {
            float along;
            float width;
            float square;
            float px, py, pz;
            float nx, ny, nz;
            float side_x, side_y, side_z;
            float left_x, left_y, left_z;

            along = Lerp(0.0f, 1.0f, item->along);
            {
                float c = turn_cosine * turn_step_cosine - turn_sine * turn_step_sine;

                turn_sine = turn_cosine * turn_step_sine + turn_sine * turn_step_cosine;
                turn_cosine = c;
            }
            Matrix3 matrix = { { {
                { turn_cosine, -turn_sine, 0.0f },
                { turn_sine, turn_cosine, 0.0f },
                { 0.0f, 0.0f, 1.0f }
            } } };

            VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(&matrix, &matrix, &basis);
            VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(&matrix, &matrix, &scale);
            {
                Vec3 offset;
                float height = item->along * 2.0f - 1.0f;

                offset.y = Sqrt(1.0f - height * height);
                offset.z = height;
                offset.x = 0.0f;
                VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&offset, &matrix, &offset);
                Vec3 position;
                Vec3 delta;
                float dx, dy, dz;

                px = trail->center->x + offset.x;
                position.x = px;
                py = trail->center->y + offset.y;
                position.y = py;
                pz = trail->center->z + offset.z;
                position.z = pz;
                if (trail->dense && item->along == 0.0f) {
                    Matrix3 next_matrix;
                    Vec3 next_offset;
                    Vec3 next;
                    float next_height;
                    Item *following;

                    VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(&next_matrix, &matrix, &basis);
                    VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(&next_matrix, &next_matrix, &scale);
                    following = item + 1;
                    next_height = following->along * 2.0f - 1.0f;
                    next_offset.y = Sqrt(1.0f - next_height * next_height);
                    next_offset.z = next_height;
                    next_offset.x = 0.0f;
                    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&next_offset, &next_matrix, &next_offset);
                    next.x = trail->center->x + next_offset.x;
                    next.y = trail->center->y + next_offset.y;
                    next.z = trail->center->z + next_offset.z;
                    Subtract(&delta, &next, &position);
                    dx = delta.x;
                    dy = delta.y;
                    dz = delta.z;
                    Copy(&previous, &position);
                } else {
                    Subtract(&delta, &position, &previous);
                    dx = delta.x;
                    dy = delta.y;
                    dz = delta.z;
                    Copy(&previous, &position);
                }
                nx = view_y * dz - view_z * dy;
                ny = view_z * dx - view_x * dz;
                nz = view_x * dy - view_y * dx;
            }
            square = nx * nx + ny * ny + nz * nz;
            width = trail->width;
            if (square > 1.0000001e-06f)
                width /= sqrtf(square);
            side_x = nx * width;
            side_y = ny * width;
            side_z = nz * width;
            left_x = px + side_x;
            left_y = py + side_y;
            left_z = pz + side_z;
            right_x = px - side_x;
            right_y = py - side_y;
            right_z = pz - side_z;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 67 of 728 words differ */
                vertex[0].s = along;
                vertex[0].t = 0.0f;
                vertex[0].q = 1.0f;
                vertex[0].r = (color & 0xFF) * 0.5f;
                vertex[0].g = ((color & 0xFF00) >> 8) * 0.5f;
                vertex[0].b = ((color & 0xFF0000) >> 16) * 0.5f;
                vertex[0].a = ((color & 0xFF000000) >> 24) * 0.5f;
                vertex[0].x = left_x;
                vertex[0].y = left_y;
                vertex[0].z = left_z;
                vertex[0].w = 1.0f;
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                Vertex *corner;

                SetTexture(&vertex[1], along, 1.0f);
                corner = &vertex[1];
                corner->r = (color & 0xFF) * 0.5f;
                corner->g = ((color & 0xFF00) >> 8) * 0.5f;
                corner->b = ((color & 0xFF0000) >> 16) * 0.5f;
                corner->a = ((color & 0xFF000000) >> 24) * 0.5f;
                corner->x = right_x;
                corner->y = right_y;
                corner->z = right_z;
                corner->w = 1.0f;
            } while (0);
            vertex += 2;
            item++;
        }
        node = node->next;
        if (node == &trail->list)
            break;
        item = node->items + node->first;
    }
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
        vertex->s = 0.0f;
        vertex->t = 0.0f;
        vertex->q = 1.0f;
        vertex->r = 0.0f;
        vertex->g = 0.0f;
        vertex->b = 0.0f;
        vertex->a = 0.0f;
        vertex->x = right_x;
        vertex->y = right_y;
        vertex->z = right_z;
        vertex->w = 1.0f;
    } while (0);
    vertex++;
    return vertex - vertices;
}
