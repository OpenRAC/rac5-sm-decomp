/* RAC5 role
 * Symbol: func_1D30D8
 * Name: DrawSpiralTrail
 * Kind: descriptive
 * Subsystem: Effects / Trails
 * Confidence: high
 * Behavior: Draw callback of a trail that winds around the line between two
 *   points. It walks the remaining entries of the trail list; for each one it
 *   takes the point at the stored fraction of the line, turns a circle
 *   direction by a fixed step and moves the point outwards by a radius that
 *   itself swings with a second angle and can grow along the line. Two
 *   vertices are written on both sides of the path, at a constant width and
 *   turned towards the view direction, in the color of the trail. The strip
 *   starts and ends with a vertex without color. The result is the number of
 *   vertices written, or 0 when the list has no live entry or fewer than four
 *   vertices fit.
 * Evidence: The accepted LEVEL_01_1E9FB0 registers this function with a
 *   record size of 20 and LEVEL_01_1E9DD8 fills the trail header: the two end
 *   points, a start angle of 0, a second start angle of pi, width, color and
 *   the pointer to the settings. func_0E7C90 is the accepted search for the
 *   first live entry. The vertex layout of 0x30 bytes is the one of the other
 *   draw callbacks.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1D30D8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1D30D8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Matrix3;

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
    float density;
    float turn_step;
    float radius;
    float radius_change;
    float growth;
    float wave_step;
    unsigned char grows;
} TrailConfig;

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
    const Vec3 *end;
    float turn;
    float wave;
    float width;
    unsigned int color;
    int unk2C;
    const TrailConfig *config;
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

extern Vec3 D_00201A88;

extern "C" {
extern float cosf(float angle);
extern float sqrtf(float x);
extern void *memset(void *p, int value, unsigned int size);
extern int func_0E7C90(Position *output, Node *head, int stride, int float_offset);
extern void func_11DE70(Matrix3 *out, const Matrix3 *a, const Matrix3 *b);
extern void func_11ECD0(Vec3 *out, const Matrix3 *m, const Vec3 *v);
int func_1D30D8(Vertex *vertices, int room, Trail *trail, View *view);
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

static __inline__ void LerpVec3(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = Lerp(a->x, b->x, t);
    out->y = Lerp(a->y, b->y, t);
    out->z = Lerp(a->z, b->z, t);
}

int func_1D30D8(Vertex *vertices, int room, Trail *trail, View *view)
{
    Position at;
    Matrix3 basis;
    Vec3 previous;
    Vec3 position;
    Matrix3 matrix;
    Vertex *vertex;
    Vertex *limit;
    Node *node;
    Item *item;
    const TrailConfig *config;
    unsigned int color;
    float view_x, view_y, view_z;
    float turn_sine, turn_cosine;
    float turn_step_sine, turn_step_cosine;
    float wave_sine, wave_cosine;
    float wave_step_sine, wave_step_cosine;
    float right_x, right_y, right_z;

    if (!func_0E7C90(&at, &trail->list, sizeof(Item), 0))
        return 0;
    config = trail->config;
    node = at.node;
    item = at.item;
    limit = vertices + (room - 1);
    if (room < 4)
        return 0;
    view_x = view->camera->forward.x;
    view_y = view->camera->forward.y;
    view_z = view->camera->forward.z;
    color = trail->color;
    Subtract(&basis.forward, trail->end, trail->start);
    Normalize(&basis.forward);
    Copy(&basis.up, &D_00201A88);
    Cross(&basis.right, &basis.up, &basis.forward);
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
    Copy(&previous, trail->start);
    SinCos(trail->turn, &turn_sine, &turn_cosine);
    SinCos(config->turn_step, &turn_step_sine, &turn_step_cosine);
    SinCos(trail->wave, &wave_sine, &wave_cosine);
    SinCos(config->wave_step, &wave_step_sine, &wave_step_cosine);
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
            float radius;
            float width;
            float square;
            float px, py, pz;
            float nx, ny, nz;
            float side_x, side_y, side_z;
            float left_x, left_y, left_z;

            LerpVec3(&position, trail->start, trail->end, item->along);
            along = Lerp(0.0f, 1.0f, item->along);
            {
                float c = turn_cosine * turn_step_cosine - turn_sine * turn_step_sine;

                turn_sine = turn_cosine * turn_step_sine + turn_sine * turn_step_cosine;
                turn_cosine = c;
            }
            {
                Matrix3 rotation;

                memset(&rotation, 0, sizeof(rotation));
                rotation.right.x = turn_cosine;
                rotation.right.y = -turn_sine;
                rotation.up.x = turn_sine;
                rotation.up.y = turn_cosine;
                rotation.forward.z = 1.0f;
                matrix = rotation;
            }
            func_11DE70(&matrix, &matrix, &basis);
            {
                float c = wave_cosine * wave_step_cosine - wave_sine * wave_step_sine;

                wave_sine = wave_cosine * wave_step_sine + wave_sine * wave_step_cosine;
                wave_cosine = c;
            }
            radius = config->radius + config->radius_change * wave_cosine;
            if (config->grows)
                radius *= config->growth * item->along;
            {
                Vec3 offset;
                Vec3 delta;

                offset.x = 0.0f;
                offset.y = radius;
                offset.z = 0.0f;
                func_11ECD0(&offset, &matrix, &offset);
                px = position.x + offset.x;
                py = position.y + offset.y;
                pz = position.z + offset.z;
                position.x = px;
                position.y = py;
                position.z = pz;
                delta.x = px - previous.x;
                delta.y = py - previous.y;
                delta.z = pz - previous.z;
                nx = view_y * delta.z - view_z * delta.y;
                ny = view_z * delta.x - view_x * delta.z;
                nz = view_x * delta.y - view_y * delta.x;
            }
            Copy(&previous, &position);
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
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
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
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 123 of 656 words differ */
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
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 28 of 656 words differ */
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
