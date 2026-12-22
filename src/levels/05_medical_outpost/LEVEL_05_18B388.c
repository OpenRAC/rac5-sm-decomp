/* RAC5 role
 * Symbol: func_18B388
 * Name: Lvl05UFO::update
 * Kind: inferred
 * Subsystem: Level 05 / UFO
 * Confidence: high
 * Behavior: Updates the small ship that flies across an area of the level.
 *   While hidden it stops its sound and waits until the player is in its
 *   volume. While shown it plays its sound, spins around its three axes, keeps
 *   their length, moves along its velocity, and fades in, stays for a random
 *   time and fades out. A solid ship keeps a collision entry up to date, and
 *   it leaves early when the player leaves the volume.
 * Evidence: The class table of the level gives the name Lvl05UFO::update.
 *   func_18BDB0 places the ship on its path, func_11FD58 and func_121498 build
 *   and apply a turn, func_082088 tests the volume with the position from
 *   func_0198F0, func_07E070 and func_07E1D8 start and stop the sound of
 *   D_001F78DC, and func_092C68 adds the collision entry to one of the grids
 *   at D_0021B3F8. At the end the object is hidden again or, with flag
 *   0x200000, given to func_079CF8.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x18B388; one complete USA placement
 */

/* LEVEL_05.REL:0x18B388 */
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

typedef struct Matrix3 {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
} Matrix3;

typedef struct TriggerVolume TriggerVolume;

typedef struct Part {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[8];
    unsigned int name;
    char pad24[0x10];
} Part;

typedef struct Model {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Object Object;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char grid;
    Object *owner;
    struct Proxy **link;
} Proxy;

typedef struct Config {
    void *path;
    TriggerVolume *volume;
    float speed;
    float shrink;
    float show_time;
    float show_spread;
    float hide_time;
    float hide_spread;
    float turn_right;
    float turn_up;
    float turn_forward;
    unsigned char solid;
} Config;

typedef struct State {
    Proxy proxy;
    Vec3 velocity;
    void *voice;
    float scale;
} State;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    Model *model;
    unsigned char part;
    unsigned char active;
    unsigned char phase;
    char pad47[0xD];
    Config *config;
    State *state;
    char pad5C[8];
    int flags;
    unsigned int color;
    char pad6C[4];
    float timer;
};

typedef struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct Grid {
    char pad00[0x68];
} Grid;

extern Sound *D_001F78DC;
extern Grid D_0021B3F8[];

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *func_0198F0(void);
extern void func_079CF8(Object *o, int notify);
extern void func_07E070(Object *o, Sound *sound, void **voice, int a3, int a4, int a5, int a6, int a7, float volume, float pitch, float near, float far);
extern void func_07E1D8(void *voice);
extern int func_07F460(Vec4 *low, Vec4 *high, Object *o);
extern int func_082088(const TriggerVolume *volume, const float *point);
extern void func_092C68(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_11FD58(Matrix3 *out, const Vec4 *axis, float angle);
extern void func_121498(Object *out, const Object *a, const Matrix3 *b);
extern void func_18BDB0(Object *o, Config *config);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Random01(void)
{
    return (float)rand() * 4.656613e-10f;
}

static inline float Random(float min, float max)
{
    float range = max - min;

    return min + range * Random01();
}

static inline void Scale(Vec4 *o, float k, const Vec4 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static inline void AddScaled(Vec4 *o, const Vec4 *a, const Vec3 *b, float k)
{
    o->x = a->x + b->x * k;
    o->y = a->y + b->y * k;
    o->z = a->z + b->z * k;
}

static inline float Square(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline int IsNear(float a, float b, float margin)
{
    return fabsf(a - b) <= margin;
}

static inline void SetLength(Vec4 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (!(square < 2.3841858e-7f)) {
        k = length / Sqrt(square);
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static inline void StopVoice(State *state)
{
    if (state->voice != 0) {
        func_07E1D8(state->voice);
        state->voice = 0;
    }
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

static inline void Insert(Proxy *p, Vec4 *low, Vec4 *high, int grid, unsigned int flags)
{
    p->grid = grid;
    func_092C68(&D_0021B3F8[grid], p, low, high, flags);
}

static inline void Link(Proxy *p, Vec4 *low, Vec4 *high, int grid, unsigned int flags)
{
    Unlink(p);
    Insert(p, low, high, grid, flags);
}

static inline unsigned int ProxyFlags(Object *o)
{
    unsigned int base;
    unsigned int plain;
    unsigned int bits;
    Part *part;

    part = &o->model->parts[o->part];
    base = o->flags & 0x1420;
    plain = base | 1;
    bits = base | 0x81;
    if (part->w0C == 0)
        bits = plain;
    if (part->w10 != 0)
        bits |= 0x100;
    if (part->w14 != 0)
        bits |= 0x200;
    if (o->model->kind == 1)
        bits |= 0x800;
    if (((unsigned int)o->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static inline void AddProxy(Proxy *p, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07F460(&low, &high, p->owner))
        Insert(p, &low, &high, IsLarge(&low, &high), flags);
}

static inline void UpdateProxy(Proxy *p, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07F460(&low, &high, p->owner))
        Link(p, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(p);
}

static inline void Leave(Object *o, State *state, const Config *config)
{
    if (config->solid)
        Unlink(&state->proxy);
    o->timer = 0.0f;
    o->phase = 2;
}

static inline void PlayVoice(Object *o, Sound *sound, void **voice)
{
    if (sound != 0)
        func_07E070(o, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_18B388(Object *o)
{
    Config *config = o->config;
    State *state = o->state;

    if (!o->active) {
        StopVoice(state);
        if (func_082088(config->volume, func_0198F0()) && o->phase == 0) {
            o->timer -= 0.033333335f;
            if (o->timer <= 0.0f) {
                func_18BDB0(o, config);
                o->active = 1;
                o->timer = 0.0f;
                o->color = 0xFFFFFF;
                o->phase = 0;
                o->flags &= ~0x20;
                o->flags &= ~0x800;
            }
        }
    } else {
        Vec4 axis;
        Matrix3 turn;

        if (o->model->parts[o->part].name == 0x88745481 && state->voice == 0) {
            PlayVoice(o, D_001F78DC, &state->voice);
        }
        if (!func_082088(config->volume, func_0198F0()))
            Leave(o, state, config);
        if (config->turn_right != 0.0f) {
            Scale(&axis, config->shrink, &o->right);
            func_11FD58(&turn, &axis, config->turn_right);
            func_121498(o, o, &turn);
        }
        if (config->turn_up != 0.0f) {
            Scale(&axis, config->shrink, &o->up);
            func_11FD58(&turn, &axis, config->turn_up);
            func_121498(o, o, &turn);
        }
        if (config->turn_forward != 0.0f) {
            Scale(&axis, config->shrink, &o->forward);
            func_11FD58(&turn, &axis, config->turn_forward);
            func_121498(o, o, &turn);
        }
        if (!(unsigned char)IsNear(Square(&o->up), state->scale, 0.00001f)) {
            SetLength(&o->right, state->scale);
            SetLength(&o->up, state->scale);
            SetLength(&o->forward, state->scale);
        }
        AddScaled(&o->pos, &o->pos, &state->velocity, config->speed);
        if (o->phase == 0) {
            o->timer += 0.033333335f;
            if (o->timer > 1.0f)
                o->timer = 1.0f;
            o->color = (o->color & 0xFFFFFF) | (int)(o->timer * 255.0f) << 24;
            if (o->timer == 1.0f) {
                if (config->solid)
                    AddProxy(&state->proxy, ProxyFlags(o) | 0x10);
                o->phase = 1;
                o->timer = config->show_time + Random(-config->show_spread, config->show_spread);
            }
        } else if (o->phase == 1) {
            o->timer -= 0.033333335f;
            if (o->timer <= 0.0f)
                Leave(o, state, config);
            else if (config->solid)
                UpdateProxy(&state->proxy, ProxyFlags(o) | 0x10);
        } else if (o->phase == 2) {
            o->timer += 0.033333335f;
            if (o->timer > 1.0f)
                o->timer = 1.0f;
            o->color = (o->color & 0xFFFFFF) | ((int)(o->timer * -255.0f) + 255) << 24;
            if (o->timer == 1.0f) {
                if (o->flags & 0x200000) {
                    func_079CF8(o, 1);
                } else {
                    o->flags |= 0x820;
                    o->active = 0;
                    o->phase = 0;
                    o->timer = config->hide_time + Random(-config->hide_spread, config->hide_spread);
                }
            }
        }
    }
}
