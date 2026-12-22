/* RAC5 role
 * Symbol: func_15B7A0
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
 *   func_048640 returns the probed target, func_15B2C8 stores a target and its
 *   needed charge, func_15B388 applies the hit and resets the slot,
 *   func_15BD78 is the shared reset. The meaning of the message shown for
 *   class key 0xC7358C6B is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x15B7A0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x15B7A0 */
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

extern Controls *D_001A1AB4;
extern Sound *D_001BDD98;
extern int D_001D04A0;
extern char D_001D5468[];
extern char D_001D5480[];
extern float D_001D5628[8];
extern float D_001D5648[2][8];
extern Vec4 D_001D5688;
extern Probe D_001D5698[2];
extern Session D_001DFC30;

extern float sqrtf(float x);
extern int func_015458(Player *player, int slot, Target *target, int result);
extern int func_015538(Target *target);
extern Cell *func_0220C8(unsigned int row, int column);
extern Matrix *func_037450(Player *player);
extern PlayerFlags func_037C00(Player *player);
extern void func_037D78(Player *player);
extern int func_0383B8(Player *player, Gadget *gadget);
extern Target *func_048640(Player *player, Vec4 *direction, Matrix *view, Vec4 *origin, int count, Probe *probe, float range);
extern int func_05D640(Player *player);
extern void func_05D688(Player *player);
extern void func_0692B0(char *marker, int enabled, Target *target, int value);
extern void func_069520(char *marker, Vec4 *position, int index, int value);
extern void func_06FCA8(Gadget *gadget, int animation, int a, int b, float blend, float start);
extern void func_0732F8(Target *target, Vec4 *out, int follow, int drift);
extern void func_073518(Gadget *gadget, int sound, Voice **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_104778(Vec4 *out, Matrix *matrix, Vec4 *in);
extern int func_112E00(void);
extern void func_15A7B0(int message);
extern void func_15B2C8(Gadget *gadget, Target *target);
extern void func_15B340(Gadget *gadget, float charge);
extern void func_15B388(Gadget *gadget, Target *target);
extern void func_15BD78(Gadget *gadget, int mode, int locked);
extern int func_15BE00(Gadget *gadget);
extern void func_15C928(Gadget *gadget);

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

void func_15B7A0(Gadget *gadget, float step)
{
    State *state = gadget->state;
    Player *player = state->player;
    Cell *cell;
    Target *target;
    Vec4 origin;
    Vec4 direction;
    int hadTarget = 0;
    int mode;

    cell = func_0220C8(13, player->index);
    func_05D640(player);
    if (state->locked)
        hadTarget = state->target != 0;
    player->w578 = 0;
    mode = gadget->mode;
    func_104778(&origin, &gadget->matrix, &D_001D5688);
    direction = func_037450(player)->forward;
    target = func_048640(player, &direction, func_037450(player), &origin, 1, &D_001D5698[state->locked],
                         D_001D5648[state->locked][cell->level]);
    if (target) {
        if (target != state->target)
            func_15B2C8(gadget, target);
        if (state->needed != -1.0f) {
            Vec4 point;

            func_037D78(player);
            func_0732F8(target, &point, 1, 0);
            func_0692B0(state->marker, 1, target, 1);
            func_069520(state->marker, &point, player->wF4 - 1, 0);
            func_05D688(player);
            player->flags |= 0x2000000000000UL;
            Sub(&player->facing, &state->target->matrix.position, &player->matrix.position);
            player->facing.y = 0.0f;
            Normalize(&player->facing);
            state->locked = 1;
            gadget->timer = 0.7f;
        } else {
            func_15B340(gadget, state->charge);
        }
    } else {
        gadget->timer -= step;
        if (gadget->timer <= 0.0f)
            func_15B340(gadget, state->charge);
    }
    if (gadget->mode == 1 && state->animation != 3) {
        state->animation = 3;
        func_06FCA8(gadget, 3, 0, 1, 0.1f, 0.0f);
    }
    if ((func_037C00(player).lo & 0x20) && func_15BE00(gadget)) {
        Pad *pad = &player->pad;

        if (D_001A1AB4->scheme == 2 ? (pad->held & 0x2200) : (pad->held & 0x2000)) {
            gadget->mode = 1;
            if (state->target && state->last != state->target) {
                state->charge = 0.0f;
                gadget->timer = 0.0f;
            }
            if (D_001BDD98 && !state->voice)
                func_073518(gadget, (int)D_001BDD98, &state->voice, 0, 0, 0, 0, 1, D_001BDD98->f14, D_001BDD98->f18,
                            D_001BDD98->f1C, D_001BDD98->f20);
            if (D_001D04A0 == 9) {
                if (D_001DFC30.rumble > 0 && D_001DFC30.rumble < 64)
                    D_001DFC30.rumble = 0x80;
            }
            if (state->target) {
                if (func_015538(state->target) && func_0383B8(state->target->state->player, gadget))
                    func_015458(player, 13, state->target, 2);
                if (state->target) {
                    if (state->locked) {
                        state->last = state->target;
                        state->charge += D_001D5628[cell->level] * step;
                        func_15C928(gadget);
                        state->status |= 1;
                        if (state->charge > state->needed) {
                            if (func_112E00() == 0 && state->target->model->key == 0xC7358C6B) {
                                if (player->local == 0)
                                    func_15A7B0((int)D_001D5468);
                                else
                                    func_15A7B0((int)D_001D5480);
                            }
                            func_15B388(gadget, state->target);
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
            func_15BD78(gadget, mode, hadTarget);
        }
    } else {
        func_15BD78(gadget, mode, hadTarget);
    }
    Copy(&state->origin, &origin);
}
