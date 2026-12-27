/* RAC5 role
 * Symbol: func_18F0F0
 * Name: UpdatePolarizerPlatform
 * Kind: recovered
 * Subsystem: Level script / Inside Clank
 * Confidence: high
 * Behavior: Update method of the polarizer platform. When the player steps
 *   on it, it calls func_0847A0 with 0x200 and goes active. While active it
 *   plays its sound, sets the view, and over 105 steps turns by a fixed angle
 *   around its forward axis and moves from its start to its target. The player
 *   keeps his place in the frame of the platform and takes over its up and
 *   forward axes. When the move ends or the player leaves, it calls
 *   func_0847A0 with 2, stops the sound and goes idle. The collision proxy is
 *   filed again on every active step.
 * Evidence: The class callback PolarizerPlatform::update points here.
 *   func_11D698, func_11EF40 and func_11EAB8 are the matrix inverse, point
 *   transform and matrix product; D_0021C8C0 is the player record, whose word
 *   at 0x334 is the object he stands on. func_0847A0 masks its argument into a
 *   global record; what the two values mean is not known.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x190580
 */

/* LEVEL_09.REL:0x190580 */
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
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Vec4 rows[3];
} Matrix3;

typedef struct {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Platform Platform;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char grid;
    Platform *owner;
    struct Proxy **link;
} Proxy;

typedef struct {
    Proxy proxy;
    char *sound;
    Vec3 target;
    char pad28[0xC];
    Vec3 view;
    Vec3 start;
    float spin;
} State;

struct Platform {
    Matrix matrix;
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float progress;
};

typedef struct {
    char pad00[0x14];
    float volume;
    float min;
    float max;
    float pitch;
} Sound;

typedef struct {
    Vec3 first;
    Vec3 second;
    Vec3 third;
} Camera;

typedef struct {
    Matrix matrix;
    char pad040[0x2B4];
    Vec4 unk2F4;
    Vec4 unk304;
    char pad314[0x20];
    Platform *ground;
    char pad338[0xB20];
    Camera camera;
} Player;

typedef struct {
    char pad00[0x68];
} Grid;

extern Sound *D_001F2794;
extern Grid D_00216E78[];
extern Player D_0021C8C0;

extern float sqrtf(float x);
extern void func_003460(Camera *camera);
extern void func_0038B8(Vec3 *view, int a, int b, float t);
extern void func_003970(int a, int b, float t);
extern int func_067780(Player *player);
extern void func_07D450(Platform *o, Sound *sound, char **handle, int a, int b, int c, int d, int e, float volume, float min, float max, float pitch);
extern void func_07D5B8(char *sound);
extern int func_07E810(Vec4 *low, Vec4 *high, Platform *o);
extern void func_0847A0(unsigned int flags);
extern void func_091CC8(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_11D4D0(Matrix3 *out, Vec4 *axis, float angle);
extern int func_11D698(Matrix *out, Matrix *in);
extern void func_11EAB8(Matrix *out, Matrix *a, Matrix3 *b);
extern void func_11EF40(Vec4 *out, Matrix *matrix, Vec4 *in);

static inline void PlaySound(Platform *o, Sound *sound, char **handle)
{
    if (sound != 0)
        func_07D450(o, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->min, sound->max, sound->pitch);
}

static inline void Copy3(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Sub(Vec4 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Mix(const float *a, const float *b, float t)
{
    return (*b - *a) * t + *a;
}

static inline void Lerp(Vec4 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = Mix(&a->x, &b->x, t);
    out->y = Mix(&a->y, &b->y, t);
    out->z = Mix(&a->z, &b->z, t);
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Transform(Vec4 *out, const Vec4 *in, const Matrix *m)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;

    AddScaled(out, &m->position, &m->right, x);
    AddScaled(out, out, &m->up, y);
    AddScaled(out, out, &m->forward, z);
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Normalize(Vec4 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (length < 2.384185791015625e-07f)
        return;
    length = Sqrt(length);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void AlignPlayer(Platform *o)
{
    Player *player = &D_0021C8C0;

    Copy(&player->unk2F4, &o->matrix.up);
    Copy(&player->unk304, &o->matrix.up);
    Copy(&player->matrix.up, &o->matrix.up);
    Cross(&player->matrix.right, &player->matrix.up, &o->matrix.forward);
    Normalize(&player->matrix.right);
    Cross(&player->matrix.forward, &player->matrix.right, &player->matrix.up);
}

static inline void Stop(Platform *o, State *state)
{
    func_0847A0(2);
    if (state->sound != 0)
        func_07D5B8(state->sound);
    o->mode = 0;
}

static inline void CopyCamera(Camera *out, const Camera *in)
{
    Copy3(&out->first, &in->first);
    Copy3(&out->second, &in->second);
    Copy3(&out->third, &in->third);
}

static inline void SetCamera(Player *player)
{
    Camera camera;

    func_003460(&camera);
    CopyCamera(&player->camera, &camera);
}

static inline void Unlink(Proxy *p)
{
    if (p->link != 0) {
        *p->link = p->next;
        if (p->next != 0)
            p->next->link = p->link;
        p->link = 0;
    }
}

static inline int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void Link(Proxy *p, Vec4 *low, Vec4 *high, int grid, unsigned int flags)
{
    Unlink(p);
    p->grid = grid;
    func_091CC8(&D_00216E78[grid], p, low, high, flags);
}

static inline unsigned int ProxyFlags(Platform *o)
{
    unsigned int bits;
    Part *part;

    part = &o->model->parts[o->part];
    bits = (o->flags & 0x1420) | 1;
    if (part->w0C != 0)
        bits |= 0x80;
    if (part->w10 != 0)
        bits |= 0x100;
    if (part->w14 != 0)
        bits |= 0x200;
    if (o->model->kind == 1)
        bits |= 0x800;
    if ((o->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static inline void UpdateProxy(Proxy *p, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07E810(&low, &high, p->owner))
        Link(p, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(p);
}

void func_18F0F0(Platform *o)
{
    State *state = o->state;
    Player *player = &D_0021C8C0;

    if (player->ground == o)
        func_003970(0x37, 0, 1.0f);
    if (o->mode == 0)
        return;
    if (o->mode == 1) {
        if (player->ground != o) {
            o->mode = 0;
        } else {
            func_0847A0(0x200);
            o->mode = 2;
        }
    } else if (o->mode == 2) {
        if (D_001F2794 != 0 && state->sound == 0)
            PlaySound(o, D_001F2794, &state->sound);
        if (player->ground != o) {
            Stop(o, state);
            return;
        }
        func_0847A0(0x200);
        if (func_067780(player))
            SetCamera(player);
        else
            func_0038B8(&state->view, 0x64, 0, (0.5f * STEP));
        o->progress += (0.009523809887468815f * STEP);
        if (o->progress > 1.0f)
            o->progress = 1.0f;
        {
            Vec4 step;
            Vec4 local;
            Matrix inverse;
            Matrix3 turn;

            Sub(&step, &state->target, &o->matrix.position);
            func_11D698(&inverse, &o->matrix);
            func_11EF40(&local, &inverse, &player->matrix.position);
            func_11D4D0(&turn, &o->matrix.forward, state->spin);
            func_11EAB8(&o->matrix, &o->matrix, &turn);
            Lerp(&o->matrix.position, &state->start, &state->target, o->progress);
            if (o->progress == 1.0f)
                Stop(o, state);
            Transform(&player->matrix.position, &local, &o->matrix);
        }
        AlignPlayer(o);
        UpdateProxy(&state->proxy, ProxyFlags(o));
    }
}
