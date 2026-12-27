/* RAC5 role
 * Symbol: func_1A31E0
 * Name: MungoDrone::update
 * Kind: recovered
 * Subsystem: Enemies / Mungo drone
 * Confidence: high
 * Behavior: Runs one frame of the drone from its state byte at 0x45. It
 *   covers the flight along its path to the last point, the flat flight to a
 *   goal while it faces the player, the descent to height 16 beside its
 *   leader, a spinning dive at the place where the player was, the flight to
 *   the point before the end of the path, a two second pause before a new
 *   start, an attack that fires two shots up to four times, and the climb to
 *   height 29. Speeds run on a spring with at most two steps per frame. It
 *   ends with the transform update of the object.
 * Evidence: The class callback table names this function as the update slot
 *   of MungoDrone. func_1A4B98 is the accepted state change of the same drone,
 *   func_1A5980 the accepted hit test of its dive, func_013898 the accepted
 *   sprung turn, and func_07C350 with func_163568 creates and launches the two
 *   shots as in the drone at LEVEL_03 0x160B28.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1A4718
 */

/* LEVEL_03.REL:0x1A4718 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float m[3][3];
} Matrix3;

typedef struct {
    float seconds;
} FrameTime;

typedef struct Volume Volume;
typedef struct Drone Drone;
typedef struct Shot Shot;

typedef struct {
    char pad_00[4];
    Vec4 *points;
    char pad_08[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad_00[8];
    float rate;
} Pose;

typedef struct {
    char pad_00[0x28];
    void (*update_transform)(Drone *drone);
} Methods;

typedef struct {
    char pad_00[0x10];
    Methods *methods;
} Type;

typedef struct {
    Vec3 velocity;
    Volume *zone;
    Drone *leader;
    Vec2 goal;
    float turn_x;
    float turn_z;
    char pad_24[0xC];
    float speed;
    float speed_step;
    float fall;
    char pad_3C[4];
    Path *path;
    float rise;
    float distance;
    Vec2 aim;
    unsigned char point;
    unsigned char fired;
    unsigned char shots;
    unsigned char below;
    Vec3 target;
    unsigned char attacking;
} Data;

struct Drone {
    Matrix matrix;
    Type *type;
    char pad_44;
    unsigned char state;
    unsigned char ended;
    char pad_47;
    Pose *pose;
    char pad_4C[8];
    Data *data;
    char pad_58[0x18];
    float timer;
};

typedef struct {
    char pad_00[0x24];
    unsigned int id;
    char pad_28[0x1C];
} MobyClass;

typedef struct {
    char pad_00[0x34];
    MobyClass *classes;
    unsigned int count;
} World;

extern "C" {
extern FrameTime D_0020791C;
extern World *D_0021F410;
extern const Vec4 D_00230D68;
extern const Vec4 D_00230D88;
extern float D_0023FC88[];
extern float D_0023FC98[3];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_013898(Drone *drone, float *turn_x, float *turn_z, Vec4 *direction, float *spring);
extern Vec4 *func_01A0E0(void);
extern int func_07B1A0(Vec4 *point);
extern Shot *func_07C350(MobyClass *type, unsigned int id, Matrix *matrix, int slot);
extern float func_07C888(Drone *drone);
extern int func_07C8B0(Drone *drone, int layer);
extern void func_07CB08(Drone *drone, unsigned int animation, float blend, int a, int b, float time);
extern int func_084588(const Volume *volume, const Vec4 *point);
extern void func_1223D0(Matrix3 *out, Vec4 *axis, float angle);
extern void func_123BD8(Matrix *out, Matrix *a, Matrix3 *b);
extern void func_124060(Vec4 *out, const Matrix *matrix, const Vec3 *point);
extern void func_163568(Shot *shot, Drone *owner, Drone *leader, float speed);
extern void func_1A4B98(Drone *drone, unsigned char state);
extern void func_1A5980(Drone *drone);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Add(Vec4 *out, const Vec4 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static inline void AddScaled(Vec4 *out, const Vec4 *in, float k)
{
    out->x += in->x * k;
    out->y += in->y * k;
    out->z += in->z * k;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Subtract(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec4 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Scale(Vec4 *out, float k, const Vec4 *in)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void SetFlat(Vec3 *out, const Vec2 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static inline void SubtractFlat(Vec4 *out, const Vec2 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline void SubtractFlat(Vec3 *out, const Vec2 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline void SubtractFlat(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline void SubtractFlat(Vec3 *v, const Vec4 *in)
{
    v->x -= in->x;
    v->z -= in->z;
}

static inline void AddFlat(Vec4 *out, const Vec4 *in)
{
    out->x += in->x;
    out->z += in->z;
}

static inline void ScaleFlat(Vec4 *v, float k)
{
    v->x *= k;
    v->z *= k;
}

static inline float LengthSquaredFlat(const Vec4 *v)
{
    return v->x * v->x + v->z * v->z;
}

static inline float LengthSquaredFlat(const Vec3 *v)
{
    return v->x * v->x + v->z * v->z;
}

static inline void ScaleFlatTo(Vec4 *out, const Vec4 *in, float length)
{
    float square = in->x * in->x + in->z * in->z;

    if (square < 2.384185791015625e-07f)
        return;
    square = length / Sqrt(square);
    out->x = square * in->x;
    out->z = square * in->z;
}

static inline void NormalizeFlat(Vec4 *v)
{
    ScaleFlatTo(v, v, 1.0f);
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    k = 1.0f / length;
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void SetLength(Vec4 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    k = length / Sqrt(square);
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void BuildAxes(Matrix *matrix, const Vec4 *up)
{
    Normalize(&matrix->forward);
    matrix->forward.w = 0.0f;
    Cross(&matrix->right, up, &matrix->forward);
    matrix->right.w = 0.0f;
    Normalize(&matrix->right);
    Cross(&matrix->up, &matrix->forward, &matrix->right);
    matrix->up.w = 0.0f;
}

static inline void TurnToward(Drone *drone, Data *data, Vec4 *direction)
{
    func_013898(drone, &data->turn_x, &data->turn_z, direction, D_0023FC88);
    Scale(&drone->matrix.right, 1.25f);
    Scale(&drone->matrix.forward, 1.25f);
}

static inline int *MinInt(int *a, int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float target, float *velocity, float stiffness, float damping, float limit)
{
    int maximum = 2;
    int frames = (int)(D_0020791C.seconds * 59.998802185058594f);
    int count = *MinInt(&frames, &maximum);
    int i;

    for (i = 0; i < count; i++) {
        float next = (target - *value) * stiffness - *velocity * damping;

        *velocity = next;
        if (next > limit)
            *velocity = limit;
        else if (next < -limit)
            *velocity = -limit;
        *value += *velocity;
    }
}

static inline void RandomDirection(Vec4 *out)
{
    float angle;
    float cosine;
    float sine;
    float planar;

    out->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-9f - 3.1415927f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    planar = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * planar;
    out->y = sine * planar;
}

static inline MobyClass *FindClass(unsigned int id)
{
    World *world = D_0021F410;
    unsigned int i;

    for (i = 0; i < world->count; i++) {
        if (world->classes[i].id == id)
            return &world->classes[i];
    }
    return 0;
}

static inline Shot *Spawn(unsigned int id, Matrix *matrix)
{
    MobyClass *type = FindClass(id);

    if (type == 0)
        return 0;
    return func_07C350(type, id, matrix, 0xFF);
}

static inline void UpdateTransform(Drone *drone)
{
    void (*update)(Drone *drone) = drone->type->methods->update_transform;

    if (update)
        update(drone);
}

extern "C" void func_1A31E0(Drone *drone, float step)
{
    Data *data = drone->data;

    data->attacking = 0;
    switch (drone->state) {
    case 1: {
        Vec4 *points = data->path->points;
        Vec4 direction;
        Vec4 move;
        Vec3 rest;

        Subtract(&direction, &points[data->point], &drone->matrix.position);
        Normalize(&direction);
        TurnToward(drone, data, &direction);
        Spring(&data->speed, (0.15f * STEP), &data->speed_step, D_0023FC98[0], D_0023FC98[1], D_0023FC98[2]);
        Copy(&move, &direction);
        Scale(&move, data->speed);
        Add(&drone->matrix.position, &move);
        Subtract(&rest, &points[data->point], &drone->matrix.position);
        if (LengthSquared(&rest) <= 0.1f) {
            data->point++;
            if (data->point == data->path->count - 1)
                func_1A4B98(drone, 2);
        }
        break;
    }
    case 2:
        if (drone->ended)
            func_1A4B98(drone, 3);
        break;
    case 3: {
        Vec4 direction;
        float square;

        Copy4(&direction, &D_00230D68);
        SubtractFlat(&direction, &data->goal, &drone->matrix.position);
        square = LengthSquaredFlat(&direction);
        if (square <= 0.5f) {
            func_1A4B98(drone, 4);
        } else {
            Vec4 toward;
            Vec4 move;

            ScaleFlat(&direction, 1.0f / Sqrt(square));
            Subtract(&toward, func_01A0E0(), &drone->matrix.position);
            TurnToward(drone, data, &toward);
            Spring(&data->speed, (3.0f / 50.0f), &data->speed_step, D_0023FC98[0], D_0023FC98[1], D_0023FC98[2]);
            Copy4(&move, &direction);
            ScaleFlat(&move, data->speed);
            AddFlat(&drone->matrix.position, &move);
        }
        break;
    }
    case 4:
        drone->timer += step;
        if (drone->timer >= 1.0f)
            func_1A4B98(drone, 3);
        break;
    case 5: {
        Vec4 direction;
        Vec4 toward;
        Vec3 rest;

        SubtractFlat(&direction, &data->goal, &drone->matrix.position);
        NormalizeFlat(&direction);
        SubtractFlat(&toward, &data->leader->matrix.position, &drone->matrix.position);
        TurnToward(drone, data, &toward);
        if (drone->matrix.position.y > 16.0f)
            drone->matrix.position.y -= data->fall * step;
        if (drone->matrix.position.y < 16.0f)
            drone->matrix.position.y = 16.0f;
        data->fall += (0.005f * STEP * STEP);
        SubtractFlat(&rest, &data->goal, &drone->matrix.position);
        if (LengthSquaredFlat(&rest) <= 0.3f) {
            if (drone->matrix.position.y == 16.0f)
                func_1A4B98(drone, 6);
        } else {
            Vec4 move;

            Spring(&data->speed, (0.33333334f * STEP), &data->speed_step, D_0023FC98[0], D_0023FC98[1], D_0023FC98[2]);
            Copy4(&move, &direction);
            ScaleFlat(&move, data->speed);
            AddFlat(&drone->matrix.position, &move);
        }
        break;
    }
    case 7: {
        Vec4 direction;
        Vec4 head;
        Vec3 rest;
        Vec4 axis;
        Matrix3 rotation;
        float part;

        Copy(&direction, &data->velocity);
        direction.y += data->rise;
        SetLength(&direction, 2.0f);
        Add(&drone->matrix.position, &direction);
        Add(&head, &drone->matrix.position, &drone->matrix.up);
        SetFlat(&rest, &data->aim);
        SubtractFlat(&rest, &head);
        part = LengthSquaredFlat(&rest) / data->distance;
        if (part > 1.0f)
            part = 1.0f;
        data->rise = (1.0f - part) * -0.3f + 0.2f;
        func_1A5980(drone);
        Scale(&axis, 1.0f / Sqrt(LengthSquared(&drone->matrix.right)), &drone->matrix.right);
        func_1223D0(&rotation, &axis, (0.40000004f * STEP));
        Add(&drone->matrix.position, &drone->matrix.up);
        func_123BD8(&drone->matrix, &drone->matrix, &rotation);
        AddScaled(&drone->matrix.position, &drone->matrix.up, -1.0f);
        if (head.y <= 16.0f || !func_084588(data->zone, &drone->matrix.position))
            func_1A4B98(drone, 9);
        break;
    }
    case 8: {
        unsigned char last = data->path->count - 2;
        Vec4 *points = data->path->points;
        Vec4 direction;
        Vec4 move;
        Vec3 rest;

        Subtract(&direction, &points[last], &drone->matrix.position);
        Normalize(&direction);
        TurnToward(drone, data, &direction);
        Spring(&data->speed, (0.15f * STEP), &data->speed_step, D_0023FC98[0], D_0023FC98[1], D_0023FC98[2]);
        Copy(&move, &direction);
        Scale(&move, data->speed);
        Add(&drone->matrix.position, &move);
        Subtract(&rest, &points[last], &drone->matrix.position);
        if (LengthSquared(&rest) <= 0.1f)
            func_1A4B98(drone, 2);
        break;
    }
    case 9:
        drone->timer += (1.0f / 25.0f);
        if (drone->timer >= 2.25f)
            func_1A4B98(drone, 1);
        break;
    case 10:
        data->attacking = 1;
        Subtract(&drone->matrix.forward, func_01A0E0(), &drone->matrix.position);
        BuildAxes(&drone->matrix, &D_00230D88);
        Scale(&drone->matrix.right, 1.25f);
        Scale(&drone->matrix.forward, 1.25f);
        Scale(&drone->matrix.up, 1.25f);
        if (data->fired == 0) {
            Vec3 moved;

            Subtract(&moved, &data->target, func_01A0E0());
            if (LengthSquared(&moved) >= 36.0f) {
                func_1A4B98(drone, 8);
                drone->ended = 0;
            }
            if (func_07C888(drone) >= 1.1f) {
                Vec4 point;

                data->fired = 1;
                data->shots++;
                Copy(&point, &drone->matrix.position);
                point.w = 1.0f;
                point.y += 1.0f;
                if (func_07B1A0(&point)) {
                    Vec4 target;
                    Matrix muzzle;
                    Vec3 offset;

                    RandomDirection(&target);
                    const Vec4 *up = &D_00230D88;
                    AddScaled(&target, func_01A0E0(), &target, 2.0f);
                    target.y += 0.5f;
                    Set(&offset, -0.388f, 0.92f, 0.49f);
                    func_124060(&muzzle.position, &drone->matrix, &offset);
                    Subtract(&muzzle.forward, &target, &muzzle.position);
                    BuildAxes(&muzzle, up);
                    muzzle.right.w = 0.0f;
                    muzzle.up.w = 0.0f;
                    muzzle.forward.w = 0.0f;
                    muzzle.position.w = 1.0f;
                    func_163568(Spawn(0xBF15E7AB, &muzzle), drone, 0, 20.0f);
                    Set(&offset, 0.283f, 0.92f, 0.543f);
                    func_124060(&muzzle.position, &drone->matrix, &offset);
                    func_163568(Spawn(0xBF15E7AB, &muzzle), drone, 0, 20.0f);
                }
            }
        } else if (data->fired == 1) {
            if (func_07C8B0(drone, 0)) {
                if (data->shots >= 4) {
                    drone->ended = 0;
                    func_1A4B98(drone, 8);
                    drone->pose->rate = 1.0f;
                } else {
                    data->fired = 0;
                    func_07CB08(drone, 8, 0.125f, 0, 1, 0.0f);
                    drone->pose->rate = 1.5f;
                }
            }
        }
        break;
    case 11:
        if (drone->matrix.position.y < 29.0f) {
            Spring(&data->speed, (2.0f / 25.0f), &data->speed_step, D_0023FC98[0], D_0023FC98[1], D_0023FC98[2]);
            drone->matrix.position.y += data->speed;
        }
        break;
    }
    UpdateTransform(drone);
}
