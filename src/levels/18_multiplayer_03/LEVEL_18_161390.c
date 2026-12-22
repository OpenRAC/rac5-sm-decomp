/* RAC5 role
 * Symbol: func_161390
 * Name: UpdateMootator
 * Kind: descriptive
 * Subsystem: Weapons / Mootator
 * Confidence: high
 * Behavior: Per-frame update of the Mootator gadget. It probes for a target
 *   in front of the holder, locks on it, moves the target marker, turns the
 *   holder toward it and restarts a short hold time, or drops the lock when
 *   the time runs out. While the trigger is held and firing is allowed it
 *   plays the charge sound and raises the charge for the locked target; when
 *   the charge passes the needed amount it applies the hit. Otherwise it
 *   resets the gadget.
 * Evidence: The class callback table names this function Mootator::update.
 *   func_046E80 returns the probed target, func_160EB8 stores a target and its
 *   needed charge, func_160F78 applies the hit and resets the slot,
 *   func_161968 is the shared reset. The meaning of the message shown for
 *   class key 0xC7358C6B is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x161390; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x161390 */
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
    unsigned int lo;
    unsigned int hi;
} PlayerFlags;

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
    int wF4;
    int index;
    int local;
    char pad100[0x1B4];
    Vec3 facing;
    char pad2C0[0x2B8];
    int w578;
    char pad57C[0x3E4];
    unsigned long flags;
} Player;

typedef struct {
    char pad00[0x24];
    unsigned int key;
} Class;

typedef struct {
    Player *player;
} TargetState;

typedef struct {
    Matrix matrix;
    Class *model;
    char pad44[0x14];
    TargetState *state;
} Target;

typedef struct {
    char pad00[0x14];
    float f14, f18, f1C, f20;
} Sound;

typedef struct Voice Voice;

typedef struct {
    Player *player;
    int animation;
    Target *target;
    float charge;
    char pad10[0x1C];
    float needed;
    Vec3 origin;
    Target *last;
    char pad40[0xC];
    unsigned char locked;
    char pad4D[0x5B];
    char marker[0xE0];
    Voice *voice;
    unsigned int status;
} State;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[0x14];
    float timer;
} Gadget;

typedef struct {
    char pad00[0x24];
    int scheme;
} Controls;

typedef struct {
    char pad00[0xD];
    unsigned char rumble;
} Session;

typedef struct {
    char pad00[0x24];
} Probe;

extern Controls *D_001A2F34;
extern Sound *D_001BF3B0;
extern int D_001D1A20;
extern char D_001D6878[];
extern char D_001D6890[];
extern float D_001D6A38[8];
extern float D_001D6A58[2][8];
extern Vec4 D_001D6A98;
extern Probe D_001D6AA8[2];
extern Session D_001DFFB0;

extern float sqrtf(float x);
extern int func_014C70(Player *player, int slot, Target *target, int result);
extern int func_014D50(Target *target);
extern Cell *func_021710(unsigned int row, int column);
extern Matrix *func_035D20(Player *player);
extern PlayerFlags func_0364D0(Player *player);
extern void func_036608(Player *player);
extern int func_036BF8(Player *player, Gadget *gadget);
extern Target *func_046E80(Player *player, Vec4 *direction, Matrix *view, Vec4 *origin, int count, Probe *probe, float range);
extern int func_05C148(Player *player);
extern void func_05C190(Player *player);
extern void func_068B00(char *marker, int enabled, Target *target, int value);
extern void func_068D70(char *marker, Vec4 *position, int index, int value);
extern void func_06F370(Gadget *gadget, int animation, int a, int b, float blend, float start);
extern void func_0729A8(Target *target, Vec4 *out, int follow, int drift);
extern void func_072BC8(Gadget *gadget, int sound, Voice **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_103040(Vec4 *out, Matrix *matrix, Vec4 *in);
extern int func_111BB8(void);
extern void func_1590B8(int message);
extern void func_160EB8(Gadget *gadget, Target *target);
extern void func_160F30(Gadget *gadget, float charge);
extern void func_160F78(Gadget *gadget, Target *target);
extern void func_161968(Gadget *gadget, int mode, int locked);
extern int func_1619F0(Gadget *gadget);
extern void func_162518(Gadget *gadget);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Sub(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_161390(Gadget *gadget, float step)
{
    State *state = gadget->state;
    Player *player = state->player;
    Cell *cell;
    Target *target;
    Vec4 origin;
    Vec4 direction;
    int hadTarget = 0;
    int mode;

    cell = func_021710(13, player->index);
    func_05C148(player);
    if (state->locked)
        hadTarget = state->target != 0;
    player->w578 = 0;
    mode = gadget->mode;
    func_103040(&origin, &gadget->matrix, &D_001D6A98);
    direction = func_035D20(player)->forward;
    target = func_046E80(player, &direction, func_035D20(player), &origin, 1, &D_001D6AA8[state->locked],
                         D_001D6A58[state->locked][cell->level]);
    if (target) {
        if (target != state->target)
            func_160EB8(gadget, target);
        if (state->needed != -1.0f) {
            Vec4 point;

            func_036608(player);
            func_0729A8(target, &point, 1, 0);
            func_068B00(state->marker, 1, target, 1);
            func_068D70(state->marker, &point, player->wF4 - 1, 0);
            func_05C190(player);
            player->flags |= 0x2000000000000UL;
            Sub(&player->facing, &state->target->matrix.position, &player->matrix.position);
            player->facing.y = 0.0f;
            Normalize(&player->facing);
            state->locked = 1;
            gadget->timer = 0.7f;
        } else {
            func_160F30(gadget, state->charge);
        }
    } else {
        gadget->timer -= step;
        if (gadget->timer <= 0.0f)
            func_160F30(gadget, state->charge);
    }
    if (gadget->mode == 1 && state->animation != 3) {
        state->animation = 3;
        func_06F370(gadget, 3, 0, 1, 0.1f, 0.0f);
    }
    if ((func_0364D0(player).lo & 0x20) && func_1619F0(gadget)) {
        Pad *pad = &player->pad;

        if (D_001A2F34->scheme == 2 ? (pad->held & 0x2200) : (pad->held & 0x2000)) {
            gadget->mode = 1;
            if (state->target && state->last != state->target) {
                state->charge = 0.0f;
                gadget->timer = 0.0f;
            }
            if (D_001BF3B0 && !state->voice)
                func_072BC8(gadget, (int)D_001BF3B0, &state->voice, 0, 0, 0, 0, 1, D_001BF3B0->f14, D_001BF3B0->f18,
                            D_001BF3B0->f1C, D_001BF3B0->f20);
            if (D_001D1A20 == 9) {
                if (D_001DFFB0.rumble > 0 && D_001DFFB0.rumble < 64)
                    D_001DFFB0.rumble = 0x80;
            }
            if (state->target) {
                if (func_014D50(state->target) && func_036BF8(state->target->state->player, gadget))
                    func_014C70(player, 13, state->target, 2);
                if (state->target) {
                    if (state->locked) {
                        state->last = state->target;
                        state->charge += D_001D6A38[cell->level] * step;
                        func_162518(gadget);
                        state->status |= 1;
                        if (state->charge > state->needed) {
                            if (func_111BB8() == 0 && state->target->model->key == 0xC7358C6B) {
                                if (player->local == 0)
                                    func_1590B8((int)D_001D6878);
                                else
                                    func_1590B8((int)D_001D6890);
                            }
                            func_160F78(gadget, state->target);
                        }
                    } else {
                        state->charge = 0.0f;
                    }
                } else {
                    state->charge = 0.0f;
                }
            } else {
                state->charge = 0.0f;
            }
        } else {
            func_161968(gadget, mode, hadTarget);
        }
    } else {
        func_161968(gadget, mode, hadTarget);
    }
    Copy(&state->origin, &origin);
}
