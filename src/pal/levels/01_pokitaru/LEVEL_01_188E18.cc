/* RAC5 role
 * Symbol: func_188E18
 * Name: UpdateLevel1Boat
 * Kind: descriptive
 * Subsystem: Moby classes / Level01Boat
 * Confidence: high
 * Behavior: Runs one frame of the level 1 boat. It marks the listed
 *   passenger objects that are done, turns the camera to a marked object for a
 *   while, and acts on the state: wait at the start or at a gate until the
 *   player stands on the boat, sail along the path with a spring for speed and
 *   heading, slow down, or sail back when the player is in the given volume. A
 *   path point can hold a stop that waits for passengers or starts a camera
 *   look. While the player rides, the motion of the boat is added to his
 *   velocity, and after he leaves it fades out.
 * Evidence: The class table names this address the update slot of
 *   Level01Boat, and the accepted activate function at 0x188878 sets up the
 *   same settings and node. func_013AB8 is the accepted spring that turns a
 *   basis, func_0809D0 and func_080B38 start and stop the sound, and
 *   func_084708 tests the volume. That the listed objects are passengers is
 *   inferred from their count and bit mask.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x18A260
 */

/* LEVEL_01.REL:0x18A260 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    char pad_00[0x0C];
    int flag_0C;
    int flag_10;
    int flag_14;
    char pad_18[0x1C];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct Object Object;

typedef struct {
    float seconds;
} Stop;

typedef struct {
    Vec3 position;
    const Stop *stop;
} PathPoint;

typedef struct {
    int w00;
    PathPoint *points;
    char pad_08[0x0C];
    unsigned short count;
} Path;

typedef struct {
    int w00;
    Matrix matrix;
    Matrix inverse;
} Attachment;

struct TriggerVolume;

typedef struct {
    Object *passengers[8];
    Path *path;
    Attachment *attachment;
    Object *views[2];
    struct TriggerVolume *volume;
    unsigned char counts[2];
} Params;

typedef struct Node {
    struct Node *next;
    char pad_04[0x0A];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    struct Node *previous;
    Vec3 target;
    Vec3 turn_speed;
    Vec3 carry;
    float acceleration;
    float speed;
    int view_time;
    char *voice;
    unsigned char point;
    unsigned char gate;
    unsigned char ready;
    unsigned char passed;
    unsigned char next_state;
    signed char view;
} Node;

struct Object {
    Matrix matrix;
    Model *model;
    unsigned char index;
    unsigned char state;
    char pad_46[0x0E];
    Params *params;
    Node *node;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float carry;
};

typedef struct {
    Matrix matrix;
    char pad_040[0x334 - 0x40];
    Object *ride;
    char pad_338[0xAA4 - 0x338];
    Vec3 velocity;
    char pad_AB0[4];
    Matrix turn;
} Player;

typedef struct {
    char pad_00[0x68];
} Grid;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

extern "C" {
extern float D_001EF29C;
extern Sound *D_002085A4;
extern Vec3 D_00217E88;
extern const Vec3 D_00222D30;
extern const SpringSettings D_00222D40;
extern const SpringSettings D_00222D50;
extern Grid D_0022F6F8[];
extern Player D_00235140;

extern float fabsf(float x);
extern float sqrtf(float x);
extern float func_0013D8(void);
extern void func_003A18(Vec4 *position, float a, float b, int flag);
extern void func_013AB8(Matrix *basis, Vec3 *speed, Vec4 *target, const SpringSettings *setting, Vec3 *up);
extern int func_0169B8(Vec4 *position, int *count, Player *player, float a);
extern void func_06AA40(Player *player, int flag);
extern int func_06AB80(Player *player);
extern void func_0809D0(Object *object, Sound *sound, char **voice, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near_distance, float far_distance);
extern void func_080B38(char *voice);
extern int func_081D90(Vec4 *low, Vec4 *high, Object *object);
extern int func_084708(const struct TriggerVolume *volume, const float *point);
extern void func_095570(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern int func_124258(Matrix *out, Matrix *in);
extern void func_124CF8(Matrix *out, Matrix *a, Matrix *b);
extern void func_126100(Vec4 *out, Matrix *matrix, Vec4 *in);
extern void func_126890(Matrix *out, Matrix *in, int flag);

static __inline__ Player *GetPlayer(void)
{
    return &D_00235140;
}

static __inline__ int IsRiding(Object *object)
{
    return GetPlayer()->ride == object;
}

static __inline__ const int &Min(const int &x, const int &y)
{
    return x < y ? x : y;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Spring(float *value, float target, float *speed, float stiffness, float damping, float limit)
{
    int count = Min((int)(D_001EF29C * 59.998802f), 2);

    if (count > 0) {
        do {
            *speed = (target - *value) * stiffness - *speed * damping;
            if (*speed > limit)
                *speed = limit;
            else if (*speed < -limit)
                *speed = -limit;
            *value += *speed;
        } while (--count);
    }
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

/* Gives a flat vector the wanted length and returns the old one. */
static __inline__ float SetLengthFlat(Vec2 *v, float wanted)
{
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(scale);
    scale = wanted / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

static __inline__ void SubtractFlat(Vec2 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ void Direct(Vec3 *v)
{
    float scale = 1.0f / Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Add(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyPoint(Vec4 *out, const Vec4 *in)
{
    out->xyz.x = in->xyz.x;
    out->xyz.y = in->xyz.y;
    out->xyz.z = in->xyz.z;
    out->w = in->w;
}

static __inline__ void Clear(Vec3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void Scale(Vec3 *out, float scale, const Vec3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ bool IsZero(float x)
{
    return fabsf(x) <= 9.999999747378752e-06f;
}

static __inline__ void Move(Object *object, float distance)
{
    AddScaled(&object->matrix.position.xyz, &object->matrix.forward.xyz, distance);
}

static __inline__ void Play(Object *object, Sound *sound, char **voice)
{
    if (sound != 0)
        func_0809D0(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
}

static __inline__ unsigned int NodeFlags(Object *object)
{
    ModelEntry *entry = &object->model->entries[object->index];
    unsigned int base = object->flags & 0x1420;
    unsigned int flags = base | 1;

    if (entry->flag_0C != 0)
        flags = base | 0x81;
    if (entry->flag_10 != 0)
        flags |= 0x100;
    if (entry->flag_14 != 0)
        flags |= 0x200;
    if (object->model->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsFar(const Vec4 *low, const Vec4 *high)
{
    float width = high->xyz.x - low->xyz.x;
    float depth = high->xyz.z - low->xyz.z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Node *node)
{
    if (node->previous != 0) {
        node->previous->next = node->next;
        if (node->next != 0)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static __inline__ void Insert(Node *node, Vec4 *low, Vec4 *high, unsigned int flags, int far)
{
    Unlink(node);
    node->far = far;
    func_095570(&D_0022F6F8[far], node, low, high, flags);
}

static __inline__ void UpdateNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_081D90(&low, &high, node->owner) != 0)
        Insert(node, &low, &high, flags, IsFar(&low, &high));
    else
        Unlink(node);
}

static __inline__ void UpdateAttachment(Attachment *attachment, Object *object)
{
    if (attachment != 0) {
        Scale(&attachment->matrix.right.xyz, D_00222D30.x, &object->matrix.right.xyz);
        Scale(&attachment->matrix.up.xyz, D_00222D30.y, &object->matrix.up.xyz);
        Scale(&attachment->matrix.forward.xyz, D_00222D30.z, &object->matrix.forward.xyz);
        CopyPoint(&attachment->matrix.position, &object->matrix.position);
        func_124258(&attachment->inverse, &attachment->matrix);
    }
}

void func_188E18(Object *object)
{
    Params *params = object->params;
    Node *node = object->node;
    Player *player;
    Vec4 local;
    Matrix matrix;
    unsigned char count = params->counts[0] + params->counts[1];
    unsigned char i;

    for (i = 0; i < count; i++) {
        Object *passenger = params->passengers[i];

        if (passenger != 0 && (passenger->flags & 7) != 1)
            node->ready |= 1 << i;
    }
    player = GetPlayer();
    if (player->ride == object) {
        func_126890(&matrix, &object->matrix, 0);
        matrix.right.w = 0.0f;
        matrix.up.w = 0.0f;
        matrix.forward.w = 0.0f;
        matrix.position.w = 1.0f;
        func_126100(&local, &matrix, &player->matrix.position);
    }
    if (node->view_time != 0 && (unsigned char)node->view < 2) {
        Vec4 *position;

        if (func_06AB80(player))
            func_06AA40(player, 0);
        position = &params->views[node->view]->matrix.position;
        func_003A18(position, 0.0f, -func_0013D8(), 0);
        func_0169B8(position, 0, 0, 0.0f);
        node->view_time--;
    }

    switch (object->state) {
    case 0:
        if (IsRiding(object)) {
            object->state = 2;
            Play(object, D_002085A4, &node->voice);
        }
        break;
    case 1:
        if (IsRiding(object)) {
            object->state = 2;
            Play(object, D_002085A4, &node->voice);
        } else if (func_084708(params->volume, &GetPlayer()->matrix.position.xyz.x)) {
            Play(object, D_002085A4, &node->voice);
            object->state = 6;
            node->point--;
            Clear(&node->turn_speed);
            node->acceleration = 0.0f;
            node->speed = 0.0f;
        }
        break;
    case 4: {
        int passed = params->counts[node->gate] + node->passed;
        int mask = (1 << passed) - 1;

        if ((node->ready & mask) == mask) {
            node->passed = passed;
            node->gate++;
            object->state = 1;
        }
        break;
    }
    case 2: {
        Path *path;
        Vec4 step;
        Vec4 heading;

        if (!IsRiding(object)) {
            func_080B38(node->voice);
            object->state = 3;
            node->next_state = 1;
        }
        Spring(&node->speed, 0.12f, &node->acceleration, D_00222D40.stiffness, D_00222D40.damping, D_00222D40.limit);
        path = params->path;
        if (node->point < path->count) {
            float distance;

            Subtract(&step.xyz, &path->points[node->point].position, &node->target);
            distance = Normalize(&step.xyz);
            AddScaled(&node->target, &step.xyz, node->speed);
            heading.w = 1.0f;
            Subtract(&heading.xyz, &node->target, &object->matrix.position.xyz);
            Direct(&heading.xyz);
            func_013AB8(&object->matrix, &node->turn_speed, &heading, &D_00222D50, &D_00217E88);
            Move(object, node->speed);
            if (distance <= node->speed) {
                const Stop *stop;

                node->point++;
                stop = path->points[node->point - 1].stop;
                if (stop != 0) {
                    float seconds = stop->seconds;

                    if (IsZero(seconds)) {
                        int passed = params->counts[node->gate] + node->passed;
                        int mask = (1 << passed) - 1;

                        if ((node->ready & mask) == mask) {
                            node->passed = passed;
                            node->gate++;
                        } else {
                            func_080B38(node->voice);
                            object->state = 3;
                            node->next_state = 4;
                        }
                    } else {
                        node->view++;
                        if (params->views[node->view] != 0)
                            node->view_time = (int)(seconds * 25.0f);
                    }
                }
            }
        } else {
            step.w = 1.0f;
            Subtract(&step.xyz, &path->points[node->point - 1].position, &object->matrix.position.xyz);
            if (Normalize(&step.xyz) <= node->speed) {
                func_080B38(node->voice);
                object->state = 3;
                node->next_state = 5;
            }
            func_013AB8(&object->matrix, &node->turn_speed, &step, &D_00222D50, &D_00217E88);
            Move(object, node->speed);
        }
        UpdateAttachment(params->attachment, object);
        UpdateNode(node, NodeFlags(object));
        break;
    }
    case 3:
        Spring(&node->speed, 0.0f, &node->acceleration, D_00222D40.stiffness, D_00222D40.damping, D_00222D40.limit);
        if (node->speed <= (0.05000000447034836f * STEP))
            object->state = node->next_state;
        else
            Move(object, node->speed);
        if (node->next_state != 5 && node->point == params->path->count) {
            Vec2 step;

            SubtractFlat(&step, &params->path->points[node->point - 1].position, &object->matrix.position.xyz);
            SetLengthFlat(&step, 1.0f);
            if (step.x * object->matrix.forward.xyz.x + step.y * object->matrix.forward.xyz.z <= 0.0f)
                node->next_state = 5;
        }
        UpdateNode(node, NodeFlags(object));
        break;
    case 5:
        if (func_084708(params->volume, &player->matrix.position.xyz.x)) {
            Path *path;
            int last;

            Play(object, D_002085A4, &node->voice);
            object->state = 6;
            path = params->path;
            last = path->count - 2;
            Copy(&node->target, &path->points[last].position);
            node->point = last - 1;
            Clear(&node->turn_speed);
            node->acceleration = 0.0f;
            node->speed = 0.0f;
        }
        break;
    case 6: {
        Path *path = params->path;

        Spring(&node->speed, 0.12f, &node->acceleration, D_00222D40.stiffness, D_00222D40.damping, D_00222D40.limit);
        if (node->point != 0) {
            Vec4 step;
            Vec4 heading;
            float distance;

            Subtract(&step.xyz, &path->points[node->point].position, &node->target);
            distance = Normalize(&step.xyz);
            AddScaled(&node->target, &step.xyz, node->speed);
            heading.w = 1.0f;
            Subtract(&heading.xyz, &object->matrix.position.xyz, &node->target);
            Direct(&heading.xyz);
            func_013AB8(&object->matrix, &node->turn_speed, &heading, &D_00222D50, &D_00217E88);
            Move(object, -node->speed);
            if (distance <= node->speed)
                node->point--;
        } else {
            Vec4 step;
            float distance;

            step.w = 1.0f;
            Subtract(&step.xyz, &object->matrix.position.xyz, &path->points[0].position);
            distance = Normalize(&step.xyz);
            func_013AB8(&object->matrix, &node->turn_speed, &step, &D_00222D50, &D_00217E88);
            Move(object, -node->speed);
            if (distance <= node->speed) {
                func_080B38(node->voice);
                object->state = 0;
                Copy(&object->matrix.position.xyz, &path->points[0].position);
                node->point = 1;
                Copy(&node->target, &path->points[2].position);
            }
        }
        UpdateNode(node, NodeFlags(object));
        break;
    }
    }

    if (player->ride == object) {
        Vec4 world;

        func_126100(&world, &object->matrix, &local);
        Subtract(&node->carry, &world.xyz, &player->matrix.position.xyz);
        Add(&player->velocity, &node->carry);
        func_124CF8(&player->turn, &matrix, &object->matrix);
        object->carry = 1.0f;
    } else if (object->carry > 0.0f) {
        AddScaled(&player->velocity, &node->carry, object->carry);
        object->carry -= 0.083333336f;
    }
}
}
