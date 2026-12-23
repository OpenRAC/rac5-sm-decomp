/* RAC5 role
 * Symbol: func_167DE0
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
 *   func_051D68 picks a target ahead of the player, func_021150 and
 *   func_080250 find the ground, func_07FBB8 and func_080010 drive the marker,
 *   and func_168570 starts the throw. The meaning of player state 30 and of
 *   glove animation 4 is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x167DE0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x167DE0 */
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

extern Game *D_0023CB2C;
extern unsigned char D_0023D4F0;
extern float D_00259228;
extern char D_002678D0[];
extern float D_0027E984;

extern int func_021150(float height, float *drop, Hit *hit, Vec4 *position, int kind, int group, void *skip);
extern int func_0243E0(Player *player);
extern int func_024EA8(int weapon, int slot);
extern void func_03F110(Player *player, int enable);
extern short func_0402B0(Player *player);
extern Matrix *func_040568(Player *player);
extern StatusBits func_040DE0(Player *player);
extern Target *func_051D68(Player *player, Vec4 *direction, Matrix *matrix, Vec4 *origin, int alive, char *config, float range);
extern int func_0703C8(Player *player);
extern void func_07FBB8(char *marker, int enabled, Target *target, int mode);
extern void func_080010(float scale, char *marker, Vec4 *position, Vec4 *normal, int mode);
extern int func_080250(Vec4 *hit, Vec4 *normal, Vec4 *from, Vec4 *step);
extern int func_084A40(Moby *moby, int a);
extern void func_168570(Moby *moby, Target *target);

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
    return func_021150(position->y - D_0027E984, drop, hit, position, 8, 0, skip);
}

void func_167DE0(Moby *moby, float dt)
{
    Player *player = moby->data->player;
    GloveData *data;
    StatusBits status;
    Vec4 direction;
    Vec4 origin;
    Target *target;
    int alive;
    int searched;

    func_03F110(player, 0);
    data = moby->data;
    status = (func_024EA8(4, player->slot), func_040DE0(player));
    alive = func_0703C8(player);
    if (data->hide != 0.0f) {
        int mode;

        data->hide -= dt;
        mode = func_0402B0(player);
        if (data->hide <= 0.0f || ((status.low & 0x20) && mode != 0x1E && data->hide <= -0.10000205039978027f)) {
            data->hide = 0.0f;
            moby->visible = 1;
        }
    }
    CountDown(&data->reload, dt);
    if (data->animation == 4) {
        if (func_084A40(moby, 0))
            moby->state = 0;
    }

    searched = 0;
    target = 0;
    Copy(&direction, &func_040568(player)->forward);
    Copy(&origin, &player->position);
    origin.y += 1.0f;
    if ((D_0023D4F0 ^ 1) != 0 && data->reload == 0.0f) {
        searched = 1;
        target = func_051D68(player, &direction, func_040568(player), &origin, alive, D_002678D0, 11.5f);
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
                    func_07FBB8(data->marker, 1, target, 1);
                    func_080010(D_00259228, data->marker, &position, &hit.normal, 0);
                }
            }
        } else {
            Vec4 step;
            Vec4 position;
            Vec4 normal;

            Scale(&step, &direction, 11.5f);
            step.y += 2.0f;
            func_07FBB8(data->marker, 0, 0, 1);
            if (func_080250(&position, &normal, &origin, &step)) {
                func_080010(D_00259228, data->marker, &position, &normal, 0);
            } else {
                Add(&origin, &step);
                step.x = 0.0f;
                step.y = -10.0f;
                step.z = 0.0f;
                if (func_080250(&position, &normal, &origin, &step))
                    func_080010(D_00259228, data->marker, &position, &normal, 0);
            }
        }
    }
    if (data->reload == 0.0f && func_0243E0(player) && (status.low & 0x20) && (moby->state == 0 || moby->state == 5)) {
        Input *input = &player->input;

        if (D_0023CB2C->mode == 2 ? input->buttons & 0x2200 : input->buttons & 0x2000) {
            if (!searched)
                target = func_051D68(player, &direction, func_040568(player), &origin, alive, D_002678D0, 11.5f);
            func_168570(moby, target);
        }
    }
}
