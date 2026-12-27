/* RAC5 role
 * Symbol: func_131EB0
 * Name: BlitzGun::update
 * Kind: descriptive
 * Subsystem: Weapons / BlitzGun (multiplayer)
 * Confidence: high
 * Behavior: Per-frame update of the Blitz Gun in a multiplayer level. It
 *   works out the muzzle point, counts down the wait after a shot and returns
 *   to the idle animation. While the player aims and has the matching upgrade
 *   it keeps one target locked, moves the lock marker and follows the target.
 *   With the charge upgrade the held fire button builds up a charge of at most
 *   7, which adds range, damage and pellets; without it the shot is released
 *   at once. When the short shot delay runs out it kicks nearby cameras,
 *   applies the direct hits, launches the remaining pellets in random
 *   directions inside the spread, and adds smoke, three flash lines and a
 *   light at the muzzle.
 * Evidence: The class callback table names it BlitzGun::update. func_132E90
 *   takes one round and starts the shot, func_132FE0 returns the number of
 *   direct hits, func_133F30 creates one BlitzGunShot, func_046E80 finds the
 *   target and func_021CA8 tests upgrades 4, 5 and 6 of weapon 3. The names of
 *   the upgrades are inferred from their effect on spread, charge and lock.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x133130
 */

/* LEVEL_18.REL:0x133130 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    char pad00[0x3C];
    int level;
} Cell;

typedef struct {
    char pad00[0x14];
    unsigned int held;
} Pad;

typedef struct {
    Matrix matrix;
    char pad40[0x80];
    Pad pad;
    char padD8[0x1C];
    int view;
    int index;
    char padFC[4];
    short action;
    char pad102[0x85E];
    unsigned long flags;
    char pad968[0x80];
    unsigned char remote;
    char pad9E9[3];
    Vec3 muzzle;
    Vec3 velocity;
} Player;

typedef struct {
    char pad00[0x3F];
    unsigned char kind;
} Class;

typedef struct {
    Matrix matrix;
    Class *model;
    char pad44[0x20];
    unsigned int flags;
} Target;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct Voice Voice;

typedef struct {
    int light;
    float fade;
    float strength;
    Vec3 position;
    unsigned int flags;
} Light;

typedef struct {
    Player *player;
    float wait;
    int animation;
    float delay;
    Target *target;
    unsigned char locked;
    char pad15[3];
    char marker[0x28];
    float charge;
    Voice *voice;
    Light light;
} State;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char mode;
    char pad46[0x12];
    State *state;
} Gadget;

typedef struct {
    char pad00[0x24];
    int scheme;
} Controls;

typedef struct {
    char pad00[0x28];
} Probe;

typedef struct {
    unsigned int colors[3];
} FlashColors;

extern "C" {
extern Controls *D_001A2F34;
extern Vec4 D_001BEA90;
extern struct {
    Sound *sound;
} D_001BEAAC;
extern Vec3 D_001CE2B8;
extern Probe D_001D2D00;
extern float D_001D2D28[8];
extern FlashColors D_001D2D48[2];
extern float D_002E2F40;

extern void *memset(void *p, int value, unsigned int size);
extern int rand(void);
extern float sqrtf(float x);
extern float func_001040(void);
extern void func_003350(int first, float x, float y, int second);
extern void func_003380(int first, float x, float y, int second);
extern void func_003680(Vec4 *position, int flag, float a, float b);
extern void func_011F40(Vec4 *origin, float inner, float outer, float force, float low, float high);
extern int func_020C88(Player *player);
extern Cell *func_021710(unsigned int row, int column);
extern int func_021CA8(int weapon, int upgrade, int index);
extern int func_021EB0(int weapon, int index);
extern Matrix *func_035D20(Player *player);
extern void func_036608(Player *player);
extern Target *func_046E80(Player *player, Vec4 *direction, Matrix *view, Vec4 *origin, int count, Probe *probe, float range);
extern int func_05C148(Player *player);
extern void func_05C190(Player *player);
extern void func_068B00(char *marker, int enabled, Target *target, int value);
extern void func_068D70(char *marker, Vec4 *position, int index, int value);
extern int func_06F218(Gadget *gadget, int flag);
extern void func_06F370(Gadget *gadget, int animation, int a, int b, float blend, float start);
extern void func_0729A8(Target *target, Vec4 *out, int follow, int drift);
extern void func_072BC8(Gadget *gadget, int sound, Voice **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_072D30(Voice *voice);
extern void func_0CB110(int enabled, Vec4 *position, unsigned int color, int tint, int texture, float size, float end_size,
                        float time, float growth, float turn);
extern void func_0D3268(int blend, void *start, void *end, float size, float growth, float frames_a, float frames_b,
                        float turn, float spin, unsigned int color, float alpha, int mode, int texture, float rate,
                        int unread, int alternate, int kind, unsigned int tint);
extern void func_103040(Vec4 *out, Matrix *matrix, Vec4 *in);
extern void func_132E90(Gadget *gadget);
extern int func_132FE0(Gadget *gadget, Vec4 *origin, Vec4 *direction, int weapon, float range, float spread, float damage, int flag);
extern void func_133CF8(Light *light);
extern void *func_133F30(Gadget *gadget, Vec4 *origin, Vec4 *direction, float range, int mode);
extern unsigned int func_1981B8(float value) __attribute__((const));

void func_131EB0(Gadget *gadget, float step);
}

inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

template <class A, class B> inline void Copy3(A *out, const B *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

inline void Add(Vec4 *out, const Vec4 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

template <class T> inline void Scale(Vec4 *out, const T *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

inline float Sqrt(float x)
{
    return sqrtf(x);
}

inline void Normalize(Vec4 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (length < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(length);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

inline void Set(Vec2 *out, float x, float y)
{
    out->x = x;
    out->y = y;
}

inline float SetLength(Vec2 *v, float wanted)
{
    float square = v->x * v->x + v->y * v->y;
    float length;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    square = wanted / length;
    v->x = square * v->x;
    v->y = square * v->y;
    return length;
}

inline void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

inline float RandomRange(float low, float high)
{
    float span = high - low;

    return rand() * 4.656613e-10f * span + low;
}

inline void ScaleTo(Vec4 *out, float scale, const Vec4 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

inline Vec3 *AsVec3(Vec4 *v)
{
    return (Vec3 *)v;
}

inline void AddLine(int blend, Vec3 *start, Vec3 *end, float size, float growth, float frames_a, float frames_b, float turn, float spin,
                    unsigned int color, float alpha, int mode, int texture, float rate, unsigned int tint)
{
    func_0D3268(blend, start, end, size, growth, frames_a, frames_b, turn, spin, color, alpha, mode, texture, rate, 1, 0, 0, tint);
}

inline int SelectAfter(unsigned int index, unsigned int split, int first, int second)
{
    return index > split ? second : first;
}

inline void AddSmoke(Vec3 *start, Vec3 *drift, float size, float frames, unsigned int index, unsigned int tint)
{
    func_0D3268(1, start, drift, size, 0.0f, frames, frames - 6.6667995f, 0.024f, 0.012f, 0x80808080, D_002E2F40,
                SelectAfter(index, 1, 1, 3), 11, 0.0f, 1, 0, 0, tint);
}

inline float RandomCentered()
{
    return rand() * 4.6566123e-10f - 0.5f;
}

inline bool UsesAlternateScheme()
{
    return D_001A2F34->scheme == 2;
}

inline int IsHeld(const Pad *pad, unsigned int buttons)
{
    return (pad->held & buttons) != 0;
}

inline bool CanCharge(const Player *player)
{
    return func_021CA8(3, 5, player->index);
}

inline void PlaySound(Gadget *gadget, Sound *sound, Voice **voice)
{
    if (sound)
        func_072BC8(gadget, (int)sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

template <class T> inline const T &Max(const T &a, const T &b)
{
    return a > b ? a : b;
}

void func_131EB0(Gadget *gadget, float step)
{
    State *state = gadget->state;
    Player *player = state->player;
    Cell *cell = func_021710(3, player->index);
    int count = func_05C148(player);
    Matrix *view = func_035D20(player);
    Matrix matrix;
    Vec4 origin;
    Vec4 direction;
    Pad *pad;
    int fire;
    int aiming;
    float damage;
    float range;
    float spread;
    int weapon;

    CopyMatrix(&matrix, &gadget->matrix);
    Normalize(&matrix.forward);
    Normalize(&matrix.right);
    Normalize(&matrix.up);
    func_036608(player);
    if (player->remote) {
        Vec4 ahead;

        Copy3(&origin, &player->muzzle);
        Scale(&ahead, &player->velocity, 0.02f);
        Add(&origin, &ahead);
    } else {
        func_103040(&origin, &matrix, &D_001BEA90);
    }
    Copy(&direction, &func_035D20(player)->forward);
    state->wait -= step;
    if (state->wait < 0.0f)
        state->wait = 0.0f;
    if (state->animation == 3 && func_06F218(gadget, 0)) {
        gadget->mode = 0;
        state->animation = 0;
        func_06F370(gadget, 0, 0, 1, 0.1f, 0.0f);
    }
    pad = &player->pad;
    fire = 0;
    aiming = UsesAlternateScheme() ? IsHeld(pad, 0x40000) : IsHeld(pad, 0xC00);
    if (func_021CA8(3, 6, player->index) && aiming && player->action != 31) {
        if (state->locked) {
            if ((state->target->flags & 0x40F) != 1) {
                Target *target = func_046E80(player, &direction, func_035D20(player), &origin, count, &D_001D2D00,
                                             D_001D2D28[cell->level] * 12.0f);

                if (target && target->model->kind == 1) {
                    state->target = target;
                    state->locked = 1;
                } else {
                    state->target = 0;
                    state->locked = 0;
                }
            }
        } else {
            Target *target = func_046E80(player, &direction, func_035D20(player), &origin, count, &D_001D2D00,
                                         D_001D2D28[cell->level] * 12.0f);

            if (target && target->model->kind == 1) {
                state->target = target;
                state->locked = 1;
            }
        }
    } else {
        state->target = 0;
        state->locked = 0;
    }
    if (state->locked && state->target) {
        Vec4 point;

        func_003350(100, 5.0f, 1.0f, 2);
        func_003380(100, 1.14f, 1.0f, 2);
        func_003680(&state->target->matrix.position, 0, 1.0f, -func_001040());
        func_0729A8(state->target, &point, 1, 0);
        func_05C190(state->player);
        func_068B00(state->marker, 1, state->target, 1);
        func_068D70(state->marker, &point, player->view - 1, 0);
    }
    if (state->wait == 0.0f && (player->flags & 0x2000000000UL) && func_020C88(player) && gadget->mode == 0 && state->charge == 0.0f
        && (D_001A2F34->scheme == 2 ? (pad->held & 0x2200) : (pad->held & 0x2000))) {
        if (CanCharge(player)) {
            state->charge = 0.1f;
            PlaySound(gadget, D_001BEAAC.sound, &state->voice);
        } else {
            fire = 1;
        }
    }
    damage = 1.0f;
    if (CanCharge(player))
        damage = 1.5f;
    if (state->charge != 0.0f && state->delay == 0.0f) {
        if ((D_001A2F34->scheme == 2 ? (pad->held & 0x2200) : (pad->held & 0x2000))) {
            if (CanCharge(player) && state->charge < 7.0f) {
                state->charge += 0.16f;
                func_0CB110(1, &origin, 0xFF2080FF, -1, 7, 1.5f, 4.2f, 0.075f, -0.012f, 0.0f);
            }
        } else {
            fire = 1;
        }
    }
    damage += state->charge * 0.14285715f * 1.5f;
    range = D_001D2D28[cell->level] * 12.0f + state->charge;
    spread = 6.0f;
    if (func_021CA8(3, 4, player->index))
        spread = 10.5f;
    weapon = cell->level + 0x39;
    if (fire)
        func_132E90(gadget);
    if (state->delay != 0.0f) {
        int mode = func_021EB0(3, state->player->index);

        state->delay -= 1.0f;
        if (state->delay <= 0.0f) {
            unsigned int hits;
            unsigned int wanted;
            unsigned int shots;
            unsigned char i;
            unsigned int j;

            state->delay = 0.0f;
            if (state->voice)
                func_072D30(state->voice);
            func_011F40(&gadget->matrix.position, 25.0f, 144.0f, 0.0f, 20.0f, 20.0f);
            hits = func_132FE0(gadget, &origin, &direction, weapon, range, spread, damage, 1);
            wanted = func_1981B8(state->charge) + 8;
            shots = Max(wanted - hits, 0U);
            for (i = 0; i < shots; i++) {
                Vec2 offset;
                Vec4 up;
                Vec4 side;
                Vec4 shot;

                state->charge = 0.0f;
                Set(&offset, RandomCentered(), RandomCentered());
                SetLength(&offset, 1.0f);
                if (offset.x < 0.0f)
                    offset.x = -offset.x;
                ScaleTo(&up, offset.x * spread * 0.5f, &view->up);
                Cross(&side, &direction, &view->up);
                Scale(&side, &side, offset.y * spread * 0.5f);
                shot.x = range * direction.x + up.x + side.x;
                shot.y = range * direction.y + up.y + side.y;
                shot.z = range * direction.z + up.z + side.z;
                Normalize(&shot);
                func_133F30(gadget, &origin, &shot, range, mode);
            }
            for (j = 0; j < 4; j++) {
                Vec4 start;
                Vec4 drift;
                float size;
                float frames;

                start.x = origin.x + RandomRange(-0.2f, 0.2f);
                start.y = origin.y + RandomRange(-0.2f, 0.2f);
                start.z = origin.z + RandomRange(-0.2f, 0.2f);
                size = RandomRange(0.75f, 2.0f);
                frames = RandomRange(20.833748f, (35.000698f / STEP));
                memset(&drift, 0, sizeof(drift));
                drift.y = 0.06f;
                AddSmoke(AsVec3(&start), AsVec3(&drift), size, frames, j, 0xFFFFFFFF);
            }
            AddLine(0, AsVec3(&origin), &D_001CE2B8, 7.5f, 0.0f, 3.3333998f, 1.6666999f, (0.5f * STEP), -0.5f, D_001D2D48[mode].colors[0], 1.0f, 1,
                        0x34, 0.0f, 0xFFFFFFFF);
            AddLine(0, AsVec3(&origin), &D_001CE2B8, 6.0f, 0.0f, 3.3333998f, 1.6666999f, -(0.5f * STEP), -0.5f, D_001D2D48[mode].colors[1], 1.0f, 1,
                        0x25, 0.0f, 0xFFFFFFFF);
            AddLine(0, AsVec3(&origin), &D_001CE2B8, 5.0f, 0.0f, 3.3333998f, 1.6666999f, (0.20000002f * STEP), -0.5f, D_001D2D48[mode].colors[2], 1.0f,
                        1, 0x34, 0.0f, 0xFFFFFFFF);
            state->light.flags |= 1;
            Copy3(&state->light.position, &origin);
            state->light.strength = 50.0f;
        }
    }
    func_133CF8(&state->light);
}
