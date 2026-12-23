/* RAC5 role
 * Symbol: func_1563A0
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
 *   func_04CC60 picks a target ahead of the player, func_0207D8 and
 *   func_0789C8 find the ground, func_078330 and func_078788 drive the marker,
 *   and func_156B30 starts the throw. The meaning of player state 30 and of
 *   glove animation 4 is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1563A0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1563A0 */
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

extern Game *D_001F3FAC;
extern unsigned char D_001F4630;
extern float D_0020F5A8;
extern char D_0021DA40[];
extern float D_0022F704;

extern int func_0207D8(float height, float *drop, Hit *hit, Vec4 *position, int kind, int group, void *skip);
extern int func_023CC8(Player *player);
extern int func_024628(int weapon, int slot);
extern void func_03A040(Player *player, int enable);
extern short func_03B158(Player *player);
extern Matrix *func_03B410(Player *player);
extern StatusBits func_03BC48(Player *player);
extern Target *func_04CC60(Player *player, Vec4 *direction, Matrix *matrix, Vec4 *origin, int alive, char *config, float range);
extern int func_06AB80(Player *player);
extern void func_078330(char *marker, int enabled, Target *target, int mode);
extern void func_078788(float scale, char *marker, Vec4 *position, Vec4 *normal, int mode);
extern int func_0789C8(Vec4 *hit, Vec4 *normal, Vec4 *from, Vec4 *step);
extern int func_07CAB8(Moby *moby, int a);
extern void func_156B30(Moby *moby, Target *target);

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
    return func_0207D8(position->y - D_0022F704, drop, hit, position, 8, 0, skip);
}

void func_1563A0(Moby *moby, float dt)
{
    Player *player = moby->data->player;
    GloveData *data;
    StatusBits status;
    Vec4 direction;
    Vec4 origin;
    Target *target;
    int alive;
    int searched;

    func_03A040(player, 0);
    data = moby->data;
    status = (func_024628(4, player->slot), func_03BC48(player));
    alive = func_06AB80(player);
    if (data->hide != 0.0f) {
        int mode;

        data->hide -= dt;
        mode = func_03B158(player);
        if (data->hide <= 0.0f || ((status.low & 0x20) && mode != 0x1E && data->hide <= -0.10000205039978027f)) {
            data->hide = 0.0f;
            moby->visible = 1;
        }
    }
    CountDown(&data->reload, dt);
    if (data->animation == 4) {
        if (func_07CAB8(moby, 0))
            moby->state = 0;
    }

    searched = 0;
    target = 0;
    Copy(&direction, &func_03B410(player)->forward);
    Copy(&origin, &player->position);
    origin.y += 1.0f;
    if ((D_001F4630 ^ 1) != 0 && data->reload == 0.0f) {
        searched = 1;
        target = func_04CC60(player, &direction, func_03B410(player), &origin, alive, D_0021DA40, 11.5f);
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
                    func_078330(data->marker, 1, target, 1);
                    func_078788(D_0020F5A8, data->marker, &position, &hit.normal, 0);
                }
            }
        } else {
            Vec4 step;
            Vec4 position;
            Vec4 normal;

            Scale(&step, &direction, 11.5f);
            step.y += 2.0f;
            func_078330(data->marker, 0, 0, 1);
            if (func_0789C8(&position, &normal, &origin, &step)) {
                func_078788(D_0020F5A8, data->marker, &position, &normal, 0);
            } else {
                Add(&origin, &step);
                step.x = 0.0f;
                step.y = -10.0f;
                step.z = 0.0f;
                if (func_0789C8(&position, &normal, &origin, &step))
                    func_078788(D_0020F5A8, data->marker, &position, &normal, 0);
            }
        }
    }
    if (data->reload == 0.0f && func_023CC8(player) && (status.low & 0x20) && (moby->state == 0 || moby->state == 5)) {
        Input *input = &player->input;

        if (D_001F3FAC->mode == 2 ? input->buttons & 0x2200 : input->buttons & 0x2000) {
            if (!searched)
                target = func_04CC60(player, &direction, func_03B410(player), &origin, alive, D_0021DA40, 11.5f);
            func_156B30(moby, target);
        }
    }
}
