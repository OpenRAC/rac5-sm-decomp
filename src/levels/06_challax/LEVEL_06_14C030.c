/* RAC5 role
 * Symbol: func_14C030
 * Name: Bombglove_update
 * Kind: descriptive
 * Subsystem: Weapons / Bomb glove
 * Confidence: high
 * Behavior: Updates the bomb glove each frame. Counts down its hide and
 *   reload timers, looks for a target within 11.5 units and puts the aim
 *   marker above the ground under it, or on the first surface along a thrown
 *   arc when there is none. When the weapon is ready and the fire button is
 *   held, starts the throw at the target, or without one.
 * Evidence: The class callback table names this function Bombglove::update.
 *   func_049358 picks a target ahead of the player, func_01EFD8 and
 *   func_071E50 find the ground, func_0717B8 and func_071C10 drive the marker,
 *   and func_14C7C0 starts the throw. The meaning of player state 30 and of
 *   glove animation 4 is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x14C030; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x14C030 */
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
    int low;
    int high;
} StatusBits;

typedef struct {
    char pad00[0x14];
    unsigned int buttons;
} Input;

typedef struct {
    char pad00[0x30];
    Vec4 position;
    char pad40[0x80];
    Input input;
    char padD8[0x20];
    int slot;
} Player;

typedef struct {
    Matrix matrix;
} Target;

typedef struct {
    Player *player;
    char pad04[0xC];
    int animation;
    float reload;
    float hide;
    char marker[0x28];
} GloveData;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    unsigned char visible;
    char pad47[0x11];
    GloveData *data;
    StatusBits status;
} Moby;

typedef struct {
    Vec4 normal;
    void *first;
    void *second;
    int kind;
    int group;
} Hit;

typedef struct {
    char pad00[0x24];
    int mode;
} Game;

extern Game *D_001E2EAC;
extern unsigned char D_001E3530;
extern float D_001FE428;
extern char D_0020C5D0[];
extern float D_0021C484;

extern int func_01EFD8(float height, float *drop, Hit *hit, Vec4 *position, int kind, int group, void *skip);
extern int func_022268(Player *player);
extern int func_022D30(int weapon, int slot);
extern void func_036A90(Player *player, int enable);
extern short func_037950(Player *player);
extern Matrix *func_037B88(Player *player);
extern StatusBits func_038400(Player *player);
extern Target *func_049358(Player *player, Vec4 *direction, Matrix *matrix, Vec4 *origin, int alive, char *config, float range);
extern int func_067940(Player *player);
extern void func_0717B8(char *marker, int enabled, Target *target, int mode);
extern void func_071C10(float scale, char *marker, Vec4 *position, Vec4 *normal, int mode);
extern int func_071E50(Vec4 *hit, Vec4 *normal, Vec4 *from, Vec4 *step);
extern int func_0766B0(Moby *moby, int a);
extern void func_14C7C0(Moby *moby, Target *target);

static __inline__ void Copy(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Scale(Vec4 *out, const Vec4 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ int IsZero(const Vec4 *v)
{
    return __builtin_fabsf(v->x * v->x + v->y * v->y + v->z * v->z) <= 1e-05f;
}

static __inline__ void CountDown(float *timer, float dt)
{
    *timer -= dt;
    if (*timer < 0.0f)
        *timer = 0.0f;
}

static __inline__ void Reset(float *value)
{
    *value = 0.0f;
}

static __inline__ unsigned char FindGround(Vec4 *position, Hit *hit, float *drop, void *skip)
{
    return func_01EFD8(position->y - D_0021C484, drop, hit, position, 8, 0, skip);
}

void func_14C030(Moby *moby, float dt)
{
    Player *player = moby->data->player;
    GloveData *data;
    StatusBits status;
    Vec4 direction;
    Vec4 origin;
    Target *target;
    int alive;
    int searched;

    func_036A90(player, 0);
    data = moby->data;
    status = (func_022D30(4, player->slot), func_038400(player));
    alive = func_067940(player);
    if (data->hide != 0.0f) {
        int mode;

        data->hide -= dt;
        mode = func_037950(player);
        if (data->hide <= 0.0f || ((status.low & 0x20) && mode != 0x1E && data->hide <= -0.10000205039978027f)) {
            data->hide = 0.0f;
            moby->visible = 1;
        }
    }
    CountDown(&data->reload, dt);
    if (data->animation == 4) {
        if (func_0766B0(moby, 0))
            moby->state = 0;
    }

    searched = 0;
    target = 0;
    Copy(&direction, &func_037B88(player)->forward);
    Copy(&origin, &player->position);
    origin.y += 1.0f;
    if ((D_001E3530 ^ 1) != 0 && data->reload == 0.0f) {
        searched = 1;
        target = func_049358(player, &direction, func_037B88(player), &origin, alive, D_0020C5D0, 11.5f);
        if (target) {
            Hit hit;
            Vec4 position;
            float drop;

            Reset(&drop);
            hit.second = 0;
            hit.first = 0;
            Copy(&position, &target->matrix.position);
            Add(&position, &target->matrix.up);
            if (FindGround(&position, &hit, &drop, target)) {
                if (!(unsigned char)IsZero(&hit.normal)) {
                    AddScaled(&position, &target->matrix.up, -drop);
                    func_0717B8(data->marker, 1, target, 1);
                    func_071C10(D_001FE428, data->marker, &position, &hit.normal, 0);
                }
            }
        } else {
            Vec4 step;
            Vec4 position;
            Vec4 normal;

            Scale(&step, &direction, 11.5f);
            step.y += 2.0f;
            func_0717B8(data->marker, 0, 0, 1);
            if (func_071E50(&position, &normal, &origin, &step)) {
                func_071C10(D_001FE428, data->marker, &position, &normal, 0);
            } else {
                Add(&origin, &step);
                step.x = 0.0f;
                step.y = -10.0f;
                step.z = 0.0f;
                if (func_071E50(&position, &normal, &origin, &step))
                    func_071C10(D_001FE428, data->marker, &position, &normal, 0);
            }
        }
    }
    if (data->reload == 0.0f && func_022268(player) && (status.low & 0x20) && (moby->state == 0 || moby->state == 5)) {
        Input *input = &player->input;

        if (D_001E2EAC->mode == 2 ? input->buttons & 0x2200 : input->buttons & 0x2000) {
            if (!searched)
                target = func_049358(player, &direction, func_037B88(player), &origin, alive, D_0020C5D0, 11.5f);
            func_14C7C0(moby, target);
        }
    }
}
