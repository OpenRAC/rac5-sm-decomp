/* RAC5 role
 * Symbol: func_1911C0
 * Name: UpdateLvl10FloorTile
 * Kind: descriptive
 * Subsystem: Level 10 / Floor tile
 * Confidence: high
 * Behavior: Per-frame update of the level 10 floor tile. When the player
 *   enters its volume the tile tells its receiver, or marks itself, and later
 *   starts to shake: it tilts around two axes with two running phases and
 *   sinks a little for 12.5 frames. Then it shrinks to a tenth of its size,
 *   waits, and falls with a growing speed until it is at height zero, where it
 *   is released. While it shrinks and falls its collision proxy is filed again
 *   each frame.
 * Evidence: The class callback table names Lvl10FloorTile::update.
 *   func_1918D0 sets the mode and saves the start matrix, func_122058 and
 *   func_122178 build rotation matrices and func_123238 multiplies matrices,
 *   func_124488 builds the scale axes, func_0823F0 and func_0955E0 file the
 *   proxy and func_07CCA0 tears the object down. The unit direction to the
 *   player is computed in the first mode but not used, and the class of the
 *   receiver is known by its number only.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x192648
 */

/* LEVEL_10.REL:0x192648 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Tile Tile;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Rec;

typedef struct {
    char pad00[4];
    Rec *recs;
    char pad08[0x37];
    unsigned char mode;
} Type;

typedef struct {
    unsigned short index;
    unsigned char kind;
    unsigned char far;
    Tile *owner;
} Proxy;

typedef struct {
    Matrix start;
    Proxy proxy;
    Vec3 size;
    float scale;
    Vec2 phase;
    float speed;
} State;

typedef struct {
    void *receiver;
    void *volume;
} Config;

struct Tile {
    Matrix transform;
    Type *type;
    unsigned char variant;
    unsigned char mode;
    char pad46[0xE];
    Config *config;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad[0x68];
} Grid;

typedef struct {
    Matrix transform;
} Hero;

extern "C" {
extern const Vec2 D_0022CC98;
extern const Vec2 D_0022CCA0;
extern Vec3 D_0022CCA8;
extern const Vec3 D_0022CCB8;
extern Grid D_00238AF8[];
extern Hero D_0023E540;

extern float sqrtf(float x);
extern float cosf(float x);
extern int func_084D08(const void *volume, const Vec4 *point);
extern int func_19B428(void *receiver, Tile *tile, Vec3 *offset, Vec3 *size);
extern void func_1918D0(Tile *tile, unsigned char mode);
extern void func_122058(Matrix *matrix, float angle);
extern void func_122178(Matrix *matrix, float angle);
extern void func_123238(Matrix *out, const Matrix *a, const Matrix *b);
extern void func_124488(Vec4 *right, Vec4 *up, Vec4 *forward, float x, float y, float z);
extern int func_0823F0(Vec4 *lo, Vec4 *hi, Tile *tile);
extern void func_095BC8(Grid *grid, unsigned int index);
extern void func_0955E0(Grid *grid, Proxy *proxy, Vec4 *lo, Vec4 *hi, unsigned int flags);
extern void func_07CCA0(Tile *tile, int notify);

}

inline float Sqrt(float x)
{
    return sqrtf(x);
}

inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

inline void Direction(Vec4 *out, const Vec4 *to, const Vec4 *from)
{
    out->x = to->x - from->x;
    out->y = to->y - from->y;
    out->z = to->z - from->z;
    Normalize(out);
}

inline void Add2(Vec2 *v, const Vec2 *step)
{
    v->x += step->x;
    v->y += step->y;
}

inline void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

inline void Set(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

inline unsigned int ProxyFlags(Tile *o)
{
    Type *type = o->type;
    Rec *rec = &type->recs[o->variant];
    unsigned int base = o->flags & 0x1420;
    unsigned int fl = base | 1;

    if (rec->w0C != 0)
        fl = base | 0x81;
    if (rec->w10 != 0)
        fl |= 0x100;
    if (rec->w14 != 0)
        fl |= 0x200;
    if (type->mode == 1)
        fl |= 0x800;
    if ((o->flags >> 3) & 1)
        fl |= 0x400;
    return fl;
}

inline int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

inline void Release(Grid *grid, Proxy *proxy)
{
    if (proxy->index != 0xFFFF) {
        func_095BC8(grid, proxy->index);
        proxy->index = 0xFFFF;
    }
}

inline void FileProxy(Proxy *proxy, Vec4 *low, Vec4 *high, int far, unsigned int flags)
{
    Release(&D_00238AF8[proxy->far], proxy);
    proxy->far = far;
    func_0955E0(&D_00238AF8[far], proxy, low, high, flags);
}

inline void UpdateProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_0823F0(&low, &high, proxy->owner) != 0) {
        FileProxy(proxy, &low, &high, IsFar(&low, &high), flags);
    } else {
        Release(&D_00238AF8[proxy->far], proxy);
    }
}

inline void MakeScale(Matrix *m, float x, float y, float z)
{
    func_124488(&m->right, &m->up, &m->forward, x, y, z);
    m->forward.w = 0.0f;
    m->up.w = 0.0f;
    m->right.w = 0.0f;
    Set(&m->position, 0.0f, 0.0f, 0.0f, 1.0f);
}

inline const Vec4 *GetPosition(const Hero *hero)
{
    return &hero->transform.position;
}

extern "C" void func_1911C0(Tile *tile)
{
    Config *config = tile->config;
    State *state = tile->state;

    switch (tile->mode) {
    case 0:
        if (config->volume && func_084D08(config->volume, GetPosition(&D_0023E540))) {
            Vec4 direction;

            Direction(&direction, &tile->transform.position, GetPosition(&D_0023E540));
            if (config->receiver) {
                if (func_19B428(config->receiver, tile, &D_0022CCA8, &state->size))
                    func_1918D0(tile, 1);
            } else {
                tile->flags |= 0x200000;
                func_1918D0(tile, 1);
            }
        }
        break;
    case 1:
        if (tile->flags & 0x200000)
            func_1918D0(tile, 2);
        break;
    case 2: {
        Matrix tilt;
        Matrix roll;
        float angle;

        Add2(&state->phase, &D_0022CCA0);
        if (state->phase.x > 3.1415927f)
            state->phase.x -= 6.2831855f;
        if (state->phase.y > 3.1415927f)
            state->phase.y -= 6.2831855f;
        angle = cosf(state->phase.x) * D_0022CC98.x;
        func_122058(&tilt, angle);
        angle = cosf(state->phase.y) * D_0022CC98.y;
        func_122178(&roll, angle);
        func_123238(&tilt, &tilt, &roll);
        state->speed -= 0.0064f;
        if (state->speed > 0.0f)
            state->start.position.y += state->speed;
        func_123238(&tile->transform, &tilt, &state->start);
        tile->timer -= 1.0f;
        if (tile->timer <= 0.0f)
            func_1918D0(tile, 3);
        break;
    }
    case 3: {
        Matrix matrix;

        state->scale -= (2.0f / 25.0f);
        if (state->scale <= 0.1f) {
            state->scale = 0.1f;
            func_1918D0(tile, 4);
        }
        Scale(&state->size, &D_0022CCB8, state->scale);
        MakeScale(&matrix, state->scale, state->scale, state->scale);
        func_123238(&tile->transform, &matrix, &state->start);
        UpdateProxy(&state->proxy, ProxyFlags(tile));
        break;
    }
    case 4:
        tile->timer -= 1.0f;
        if (tile->timer <= 0.0f)
            func_1918D0(tile, 5);
        break;
    case 5:
        state->speed -= (0.011111112f * STEP * STEP);
        if (state->speed < -(0.6666667f * STEP))
            state->speed = -(0.6666667f * STEP);
        tile->transform.position.y += state->speed;
        if (tile->transform.position.y <= 0.0f) {
            func_07CCA0(tile, 1);
            break;
        }
        UpdateProxy(&state->proxy, ProxyFlags(tile));
        break;
    }
}
