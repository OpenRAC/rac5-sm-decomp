/* RAC5 role
 * Symbol: func_157500
 * Name: Butterfly::update
 * Kind: descriptive
 * Subsystem: Ambient objects / Butterfly
 * Confidence: high
 * Behavior: Per-frame update of a butterfly. The distance to the camera
 *   selects its mode: within 48 units it is drawn, up to 50 units it only
 *   moves, and beyond that nothing is done; it gets a new random look when it
 *   comes back into range. It turns toward the next point of its path, moves
 *   along it and wraps to the first point at the end. A second damped motion
 *   around that point gives the flutter, with a new random target after each
 *   delay. When it is drawn, two wings are written as a strip of six textured
 *   vertices whose angle follows the sine of a timer, and beyond 46 units the
 *   size is scaled down.
 * Evidence: The class callback table names it Butterfly::update. func_158338
 *   draws the random color, size and speeds of the same record, func_158710
 *   draws the next flutter target, and func_098970 receives the vertex block,
 *   the count of six and the draw state with the texture number from
 *   D_00297E44. The meaning of the draw state bits is not described here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x157500; one complete USA placement
 */

/* LEVEL_01.REL:0x157500 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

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
    float stiffness;
    float damping;
    float limit;
    float pad_0C;
} SpringSettings;

typedef struct {
    Vec3 position;
    float value;
} PathPoint;

typedef struct {
    char pad_00[4];
    PathPoint *points;
    char pad_08[0xC];
    unsigned short count;
} Path;

typedef struct {
    Vec4 flutter_speed;
    Vec4 flutter_direction;
    Vec4 flutter_position;
    Vec4 flutter_target;
    Vec3 turn_speed;
    Path *path;
    float speed;
    char pad_54[8];
    float animation_rate;
    float rate_speed;
    float rate;
    float rate_target;
    unsigned short delay;
    unsigned char point;
} State;

typedef struct {
    unsigned int color;
    float size;
} Parameters;

typedef struct {
    Matrix matrix;
    char pad_40[5];
    unsigned char mode;
    char pad_46[0xE];
    State *state;
    Parameters *parameters;
    char pad_5C[0x14];
    float timer;
} Object;

extern "C" {
extern float D_001EF29C;
extern int D_00210978[];
extern int D_002109A0[];
extern Vec4 D_00217E88;
extern SpringSettings D_0021DF48;
extern SpringSettings D_0021DF58;
extern SpringSettings D_0021DF68;
extern int D_00297E44;
extern int D_0029C608[];
extern int D_0029C610[];
extern int D_0029C628[];
extern int D_0029C630[];
extern int D_0029C638[];

extern float cosf(float angle);
extern float sinf(float angle);
extern float sqrtf(float value);
extern void func_013AB8(Matrix *basis, void *speed, Vec4 *target, SpringSettings *settings, Vec4 *up);
extern Matrix *func_01A2E0(void);
extern int func_098970(int vertices, int count, int state, int d, int e, void *mesh, unsigned int view);
extern void func_125128(Matrix *out, Matrix *a, Matrix *b);
extern void func_158338(Object *object);
extern void func_158710(Object *object);
void func_157500(Object *object);
}

inline const int &Min(const int &a, const int &b)
{
    return a < b ? a : b;
}

inline void Spring(float *position, float *velocity, float target, float stiffness, float damping, float limit, int steps)
{
    if (steps > 0) {
        do {
            float speed = (target - *position) * stiffness - *velocity * damping;

            *velocity = speed;
            if (speed > limit)
                *velocity = limit;
            else if (speed < -limit)
                *velocity = -limit;
            *position += *velocity;
        } while (--steps);
    }
}

inline void StepSpring(float *position, float *velocity, float target, const SpringSettings *settings)
{
    int steps = (int)(D_001EF29C * 59.998802f);

    Spring(position, velocity, target, settings->stiffness, settings->damping, settings->limit, Min(steps, 2));
}

template <class A, class B> inline float DistanceSquared(const A *a, const B *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

template <class A, class B> inline void Sub(Vec4 *out, const A *a, const B *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

inline void SetPoint(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

inline void AddScaled(Vec4 *out, const Vec4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

inline float Normalize(Vec4 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float root;
    float scale;

    if (length < 2.384185791015625e-07f)
        return 0.0f;
    root = sqrtf(length);
    scale = 1.0f / root;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return root;
}

inline float CameraDistance(const Vec4 *position)
{
    return DistanceSquared(position, &func_01A2E0()->position);
}

inline float Sqrt(float value)
{
    return sqrtf(value);
}

inline float SinFromCos(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

inline Vertex *Reserve(int count, int state, unsigned int view)
{
    int cursor = D_0029C608[view];
    int mask = D_002109A0[(state >> 2) & 0xF] - 1;
    int start = (cursor + mask) & ~mask;
    int left = D_0029C610[view] - (start - cursor);
    int size = D_00210978[(state >> 2) & 0xF] * count;
    int end;

    if (left < size)
        return 0;
    end = start + size;
    left -= size;
    D_0029C628[view] = 0;
    D_0029C630[view] = 0;
    D_0029C638[view] = -1;
    D_0029C610[view] = left;
    D_0029C608[view] = end;
    if (!func_098970(start, count, state, 0, 0, 0, view))
        return 0;
    return (Vertex *)start;
}

#define SET_VERTEX(vertex, ts, tt, color, px, py, pz)   \
    do {                                                \
        Vertex *out = (vertex);                         \
        out->s = (ts);                                  \
        out->t = (tt);                                  \
        out->q = 1.0f;                                  \
        out->r = ((color) & 0xFF) * 0.5f;               \
        out->g = (((color) & 0xFF00) >> 8) * 0.5f;      \
        out->b = (((color) & 0xFF0000) >> 16) * 0.5f;   \
        out->a = (((color) & 0xFF000000) >> 24) * 0.5f; \
        out->x = (px);                                  \
        out->y = (py);                                  \
        out->z = (pz);                                  \
        out->w = 1.0f;                                  \
    } while (0)

void func_157500(Object *object)
{
    State *state = object->state;
    Parameters *parameters = object->parameters;
    float distance = CameraDistance(&object->matrix.position);

    switch (object->mode) {
    case 0:
        if (distance <= 2500.0f) {
            func_158338(object);
            object->mode = 1;
        } else {
            object->mode = 3;
        }
        break;
    case 2:
    case 3:
        if (distance <= 2304.0f) {
            func_158338(object);
            object->mode = 1;
        } else if (distance <= 2500.0f) {
            object->mode = 2;
        } else {
            object->mode = 3;
        }
        break;
    case 1:
        if (distance > 2304.0f)
            object->mode = 2;
        break;
    }
    if (object->mode == 3)
        return;

    Path *path = state->path;
    Vec4 direction;
    Matrix flutter;
    Vec4 offset;
    Matrix model;
    float length;

    Sub(&direction, &path->points[state->point].position, &object->matrix.position);
    length = Normalize(&direction);
    func_013AB8(&object->matrix, &state->turn_speed, &direction, &D_0021DF48, &D_00217E88);
    AddScaled(&object->matrix.position, &object->matrix.forward, state->speed);
    if (length <= state->speed + 0.2f) {
        state->point++;
        if (state->point == path->count)
            state->point = 0;
    }
    if (state->delay == 0)
        func_158710(object);
    else
        state->delay--;
    StepSpring(&state->rate, &state->rate_speed, state->rate_target, &D_0021DF68);
    Sub(&offset, &state->flutter_target, &state->flutter_position);
    Normalize(&offset);
    Copy(&flutter.forward, &state->flutter_direction);
    func_013AB8(&flutter, &state->flutter_speed, &offset, &D_0021DF58, &D_00217E88);
    Copy(&state->flutter_direction, &flutter.forward);
    AddScaled(&state->flutter_position, &flutter.forward, state->speed);
    SetPoint(&flutter.position, &state->flutter_position);
    flutter.position.w = 1.0f;
    func_125128(&model, &flutter, &object->matrix);
    object->timer += state->animation_rate;
        if (object->mode == 1) {
            Vertex *vertex = Reserve(6, 0x5000F019 | (D_00297E44 << 16), 0);
            float size;
            float angle, cosine, sine;
            float height, width;
            unsigned int color;
            float across_x, across_y, across_z;
            float raise_x, raise_y, raise_z;
            float left_x, left_y, left_z;
            float right_x, right_y, right_z;
            float front_x, front_y, front_z;
            float x, y, z;

            if (vertex == 0)
                return;
            size = parameters->size;
            if (distance > 2116.0f)
                size *= (46.0f - sqrtf(distance)) * 0.5f;
            angle = sinf(object->timer) * 0.7853982f;
            cosine = cosf(angle);
            sine = SinFromCos(angle, cosine);
            height = sine * size;
            width = cosine * size;
            color = parameters->color;
            across_x = width * model.right.x;
            across_y = width * model.right.y;
            across_z = width * model.right.z;
            raise_x = height * model.up.x;
            raise_y = height * model.up.y;
            raise_z = height * model.up.z;
            left_x = raise_x - across_x;
            left_y = raise_y - across_y;
            left_z = raise_z - across_z;
            right_x = raise_x + across_x;
            right_y = raise_y + across_y;
            right_z = raise_z + across_z;
            front_x = size * model.forward.x;
            front_y = size * model.forward.y;
            front_z = size * model.forward.z;
            x = model.position.x;
            y = model.position.y;
            z = model.position.z;
            SET_VERTEX(vertex + 0, 0.75f, 1.0f, 0u, x - front_x + left_x, y - front_y + left_y, z - front_z + left_z);
            SET_VERTEX(vertex + 1, 0.75f, 0.0f, color, x + front_x + left_x, y + front_y + left_y, z + front_z + left_z);
            SET_VERTEX(vertex + 2, 0.0f, 1.0f, color, x - front_x, y - front_y, z - front_z);
            SET_VERTEX(vertex + 3, 0.0f, 0.0f, color, x + front_x, y + front_y, z + front_z);
            SET_VERTEX(vertex + 4, 0.75f, 1.0f, color, x - front_x + right_x, y - front_y + right_y, z - front_z + right_z);
            SET_VERTEX(vertex + 5, 0.75f, 0.0f, 0u, x + front_x + right_x, y + front_y + right_y, z + front_z + right_z);
        }
}
