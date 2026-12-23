/* RAC5 role
 * Symbol: func_14BE88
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
 *   func_045BE8 picks a target ahead of the player, func_01EA28 and
 *   func_073130 find the ground, func_072A98 and func_072EF0 drive the marker,
 *   and func_14C618 starts the throw. The meaning of player state 30 and of
 *   glove animation 4 is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x14BE88; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x14BE88 */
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

extern Game *D_001C4C2C;
extern unsigned char D_001C52B0;
extern float D_001E0328;
extern char D_001EE6A8[];
extern float D_001FB604;

extern int func_01EA28(float height, float *drop, Hit *hit, Vec4 *position, int kind, int group, void *skip);
extern int func_021A40(Player *player);
extern int func_022400(int weapon, int slot);
extern void func_033138(Player *player, int enable);
extern short func_034250(Player *player);
extern Matrix *func_034508(Player *player);
extern StatusBits func_034D80(Player *player);
extern Target *func_045BE8(Player *player, Vec4 *direction, Matrix *matrix, Vec4 *origin, int alive, char *config, float range);
extern int func_0641D0(Player *player);
extern void func_072A98(char *marker, int enabled, Target *target, int mode);
extern void func_072EF0(float scale, char *marker, Vec4 *position, Vec4 *normal, int mode);
extern int func_073130(Vec4 *hit, Vec4 *normal, Vec4 *from, Vec4 *step);
extern int func_0771B0(Moby *moby, int a);
extern void func_14C618(Moby *moby, Target *target);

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
    return func_01EA28(position->y - D_001FB604, drop, hit, position, 8, 0, skip);
}

void func_14BE88(Moby *moby, float dt)
{
    Player *player = moby->data->player;
    GloveData *data;
    StatusBits status;
    Vec4 direction;
    Vec4 origin;
    Target *target;
    int alive;
    int searched;

    func_033138(player, 0);
    data = moby->data;
    status = (func_022400(4, player->slot), func_034D80(player));
    alive = func_0641D0(player);
    if (data->hide != 0.0f) {
        int mode;

        data->hide -= dt;
        mode = func_034250(player);
        if (data->hide <= 0.0f || ((status.low & 0x20) && mode != 0x1E && data->hide <= -0.10000205039978027f)) {
            data->hide = 0.0f;
            moby->visible = 1;
        }
    }
    CountDown(&data->reload, dt);
    if (data->animation == 4) {
        if (func_0771B0(moby, 0))
            moby->state = 0;
    }

    searched = 0;
    target = 0;
    Copy(&direction, &func_034508(player)->forward);
    Copy(&origin, &player->position);
    origin.y += 1.0f;
    if ((D_001C52B0 ^ 1) != 0 && data->reload == 0.0f) {
        searched = 1;
        target = func_045BE8(player, &direction, func_034508(player), &origin, alive, D_001EE6A8, 11.5f);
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
                    func_072A98(data->marker, 1, target, 1);
                    func_072EF0(D_001E0328, data->marker, &position, &hit.normal, 0);
                }
            }
        } else {
            Vec4 step;
            Vec4 position;
            Vec4 normal;

            Scale(&step, &direction, 11.5f);
            step.y += 2.0f;
            func_072A98(data->marker, 0, 0, 1);
            if (func_073130(&position, &normal, &origin, &step)) {
                func_072EF0(D_001E0328, data->marker, &position, &normal, 0);
            } else {
                Add(&origin, &step);
                step.x = 0.0f;
                step.y = -10.0f;
                step.z = 0.0f;
                if (func_073130(&position, &normal, &origin, &step))
                    func_072EF0(D_001E0328, data->marker, &position, &normal, 0);
            }
        }
    }
    if (data->reload == 0.0f && func_021A40(player) && (status.low & 0x20) && (moby->state == 0 || moby->state == 5)) {
        Input *input = &player->input;

        if (D_001C4C2C->mode == 2 ? input->buttons & 0x2200 : input->buttons & 0x2000) {
            if (!searched)
                target = func_045BE8(player, &direction, func_034508(player), &origin, alive, D_001EE6A8, 11.5f);
            func_14C618(moby, target);
        }
    }
}
