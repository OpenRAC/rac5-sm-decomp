/* RAC5 role
 * Symbol: func_17E1B8
 * Name: Lvl09CPUFan::update
 * Kind: descriptive
 * Subsystem: Actors / CPU fan
 * Confidence: high
 * Behavior: Starts the fan sound while the camera position record is near
 *   enough. Once the fan is switched off it lowers the spin speed by 0.01 per
 *   call, and at zero it clears a proxy flag bit and stops the sound. It
 *   rotates the object about its own axis, refreshes the collision proxy, and
 *   when the position from func_019710 is within 10 units and a probe touches
 *   this object it passes a tuning value to func_0198A0.
 * Evidence: The class table names this slot Lvl09CPUFan::update. func_07D450
 *   and func_07D5B8 start and stop the sound of D_001F2478, func_091CC8 files
 *   the proxy in the D_00216E78 grid, and func_01ED08 returns the touched
 *   object. Whose position func_019710 returns is not proven here.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x17E1B8; one complete USA placement
 */

/* LEVEL_09.REL:0x17E1B8 */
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
    Vec4 rows[3];
} Matrix3;

typedef struct Part {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Part;

typedef struct Model {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Fan Fan;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char grid;
    Fan *owner;
    struct Proxy **link;
} Proxy;

typedef struct State {
    char *sound;
    Proxy proxy;
} State;

typedef struct Setup {
    int trigger;
} Setup;

struct Fan {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    Model *model;
    unsigned char part;
    char pad45;
    unsigned char mode;
    char pad47[0xD];
    Setup *setup;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float speed;
};

typedef struct Sound {
    char pad00[0x14];
    float volume;
    float min;
    float max;
    float pitch;
} Sound;

typedef struct ProxyBits {
    unsigned int value;
} ProxyBits;

typedef struct Camera {
    char pad00[0x30];
    Vec4 pos;
} Camera;

typedef struct Hit {
    char pad00[0x10];
    Fan *object;
    int type;
} Hit;

typedef struct Grid {
    char pad00[0x68];
} Grid;

typedef struct Tuning {
    char pad00[0x20];
    float values[1][4][4];
} Tuning;

extern Camera D_0021C8C0;
extern ProxyBits D_001F2474;
extern Sound *D_001F2478;
extern Grid D_00216E78[];
extern Tuning D_00203A00;
extern int D_002043F0;

extern void func_07D450(Fan *o, Sound *sound, char **handle, int a, int b, int c, int d, int e, float volume, float min, float max, float pitch);
extern void func_07D5B8(char *sound);
extern int func_019880(int trigger);
extern void func_11D4D0(Matrix3 *out, Vec4 *axis, float angle);
extern void func_11EAB8(Fan *out, Fan *a, Matrix3 *b);
extern int func_07E810(Vec4 *low, Vec4 *high, Fan *o);
extern void func_091CC8(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_019710(Vec4 *out);
extern float func_01ED08(Vec4 *normal, Hit *hit, Vec4 *from, float radius, int a, int b, int c);
extern int func_027298(void);
extern int func_0198A0(int a, int b, Vec4 *normal, Vec4 *direction, Fan *o, float damage, float lift);

static __inline__ float DistanceSquared2D(Fan *a, Camera *b)
{
    float dx = a->pos.x - b->pos.x;
    float dz = a->pos.z - b->pos.z;

    return dx * dx + dz * dz;
}

static __inline__ void PlaySound(Fan *o, Sound *sound, char **handle)
{
    if (sound != 0)
        func_07D450(o, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->min, sound->max, sound->pitch);
}

static __inline__ void Unlink(Proxy *p)
{
    if (p->link != 0) {
        *p->link = p->next;
        if (p->next != 0)
            p->next->link = p->link;
        p->link = 0;
    }
}

static __inline__ int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Link(Proxy *p, int grid, Vec4 *low, Vec4 *high, unsigned int flags)
{
    Unlink(p);
    p->grid = grid;
    func_091CC8(&D_00216E78[grid], p, low, high, flags);
}

static __inline__ unsigned int ProxyFlags(Fan *o)
{
    unsigned int bits;
    unsigned int keep;
    unsigned int plain;
    Part *part;

    part = &o->model->parts[o->part];
    keep = o->flags & 0x1420;
    plain = keep | 1;
    bits = keep | 0x81;
    if (part->w0C == 0)
        bits = plain;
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

static __inline__ void UpdateProxy(Proxy *p, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07E810(&low, &high, p->owner))
        Link(p, IsLarge(&low, &high), &low, &high, flags);
    else
        Unlink(p);
}

static __inline__ void Sub(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Set(Vec4 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ float GetTuning(int column)
{
    return D_00203A00.values[D_002043F0 - 1][func_027298()][column];
}

void func_17E1B8(Fan *o)
{
    State *state = o->state;
    Setup *setup = o->setup;
    Matrix3 turn;

    if (state->sound == 0) {
        if (DistanceSquared2D(o, &D_0021C8C0) < D_001F2478->max)
            PlaySound(o, D_001F2478, &state->sound);
    }
    if (o->mode == 1) {
        o->speed -= 0.01f;
        if (o->speed < 0.0f)
            o->speed = 0.0f;
        if (o->speed == 0.0f) {
            o->flags |= 0x10;
            D_001F2474.value &= ~8;
            if (state->sound != 0)
                func_07D5B8(state->sound);
        }
    }
    if (func_019880(setup->trigger))
        o->mode = 1;
    func_11D4D0(&turn, &o->right, o->speed);
    func_11EAB8(o, o, &turn);
    UpdateProxy(&state->proxy, ProxyFlags(o) | D_001F2474.value);
    {
        Vec4 near;
        Vec4 delta;

        func_019710(&near);
        Sub(&delta, &near, &o->pos);
        if (delta.x * delta.x + delta.z * delta.z <= 100.0f) {
            Vec4 from;
            Vec4 normal;
            Hit hit;

            Set(&from, near.x, near.y + 0.75f, near.z);
            if (func_01ED08(&normal, &hit, &from, 0.6f, 0x29, 9, 0) != 0.0f && hit.type == 2 && hit.object == o) {
                float damage = GetTuning(0);

                func_0198A0(2, 1, &normal, &o->forward, o, damage, 0.0f);
            }
        }
    }
}
