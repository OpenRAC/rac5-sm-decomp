/* RAC5 role
 * Symbol: func_135A20
 * Name: UpdateBombGlove
 * Kind: descriptive
 * Subsystem: Weapons / Bomb glove
 * Confidence: high
 * Behavior: Per-frame update of the bomb glove. Runs the reload and hold
 *   timers and marks the glove ready when the hold time ends. While the reload
 *   time is zero it probes for a target within 11.5 units and places the aim
 *   marker on the ground under the target, or on the first surface hit by a
 *   ray along the view or downward from its end. When the holder may fire and
 *   presses the button it throws at the target.
 * Evidence: The class callback table names this function Bombglove::update.
 *   func_047EA0 returns the probed target, func_06A108 casts the marker rays,
 *   func_069A70 and func_069EC8 set and draw the marker, and func_1361B0 is
 *   the throw of the same class. The meaning of animation 30, which delays the
 *   ready mark, is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x135A20; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x135A20 */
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
    char pad00[0x54];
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
} Player;

typedef struct {
    Matrix matrix;
} Target;

typedef struct {
    char pad00[4];
    float angle1;
    float angle2;
    char pad0C[0x10];
    int shape1;
    int shape2;
} Marker;

typedef struct {
    Player *player;
    char pad04[0xC];
    int animation;
    float wait;
    float hold;
    Marker marker;
} State;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char mode;
    unsigned char ready;
    char pad47[0x11];
    State *state;
} Gadget;

typedef struct {
    char pad00[0x24];
    int scheme;
} Controls;

typedef struct {
    char pad00[0x24];
} Probe;

typedef struct {
    Vec4 normal;
    int object;
    int surface;
} Hit;

extern "C" {
extern Controls *D_001950B4;
extern Probe D_001C4E68;
extern float D_001CF704;
extern float D_001B7758;

extern bool func_01E068(float *distance, Hit *hit, Vec4 *point, int mask, int flags, Target *target, float height);
extern int func_020FC0(Player *player);
extern Cell *func_021A48(unsigned int row, int column);
extern void func_035CF8(void *object, int enable);
extern short func_036BE8(Player *player);
extern Matrix *func_036DA0(Player *player);
extern PlayerFlags func_037550(Player *player);
extern Target *func_047EA0(Player *player, Vec4 *direction, Matrix *view, Vec4 *origin, int count, Probe *probe, float range);
extern int func_05D070(Player *player);
extern void func_069A70(Marker *marker, int enabled, Target *target, int value);
extern void func_069EC8(float offset, Marker *marker, Vec4 *position, Vec4 *normal, int view);
extern int func_06A108(Vec4 *hit, Vec4 *normal, Vec4 *from, Vec4 *ray);
extern int func_070188(Gadget *gadget, int flag);
extern void func_1361B0(Gadget *gadget, Target *target);

void func_135A20(Gadget *gadget, float step);
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Load(Vec4 *out, const float *in)
{
    out->x = in[0];
    out->y = in[1];
    out->z = in[2];
}

static inline void Add(Vec4 *out, const Vec4 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static inline void AddScaled(Vec4 *out, const Vec4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static inline void Scale(Vec4 *out, const Vec4 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static inline float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline bool IsZero(float x)
{
    return __builtin_fabsf(x) <= 0.00001f;
}

static inline bool FindGround(float *distance, Hit *hit, Vec4 *point, Target *target)
{
    return func_01E068(distance, hit, point, 8, 0, target, point->y - D_001CF704);
}

static inline void Place(Marker *marker, Vec4 *position, Vec4 *normal, int view)
{
    func_069EC8(D_001B7758, marker, position, normal, view - 1);
}

void func_135A20(Gadget *gadget, float step)
{
    Player *player = gadget->state->player;
    State *state;

    func_035CF8(player, 0);
    state = gadget->state;
    func_021A48(4, player->index);
    PlayerFlags flags = func_037550(player);
    int count = func_05D070(player);
    Vec4 direction;
    Vec4 origin;
    Target *target;
    int probed;

    if (state->hold != 0.0f) {
        int action;

        state->hold -= step;
        action = func_036BE8(player);
        if (state->hold <= 0.0f || ((flags.lo & 0x20) && action != 30 && state->hold <= -0.05000102519989014f)) {
            state->hold = 0.0f;
            gadget->ready = 1;
        }
    }
    state->wait -= step;
    if (state->wait < 0.0f)
        state->wait = 0.0f;
    if (state->animation == 4 && func_070188(gadget, 0))
        gadget->mode = 0;
    Copy(&direction, &func_036DA0(player)->forward);
    Copy(&origin, &player->matrix.position);
    origin.y += 1.0f;
    probed = 0;
    target = 0;
    if (state->wait == 0.0f) {
        probed = 1;
        target = func_047EA0(player, &direction, func_036DA0(player), &origin, count, &D_001C4E68, 11.5f);
        if (target) {
            Hit hit;
            Vec4 tip;
            float distance = 0.0f;

            hit.surface = 0;
            hit.object = 0;
            Load(&tip, &target->matrix.position.x);
            Add(&tip, &target->matrix.up);
            if (FindGround(&distance, &hit, &tip, target)) {
                if (!IsZero(LengthSquared(&hit.normal))) {
                    AddScaled(&tip, &target->matrix.up, -distance);
                    func_069A70(&state->marker, 1, target, 1);
                    Place(&state->marker, &tip, &hit.normal, player->view);
                }
            }
        } else {
            Vec4 ray;
            Vec4 contact;
            Vec4 normal;

            Scale(&ray, &direction, 11.5f);
            ray.y += 2.0f;
            func_069A70(&state->marker, 0, 0, 1);
            if (func_06A108(&contact, &normal, &origin, &ray)) {
                Place(&state->marker, &contact, &normal, player->view);
            } else {
                Add(&origin, &ray);
                ray.x = 0.0f;
                ray.y = -10.0f;
                ray.z = 0.0f;
                if (func_06A108(&contact, &normal, &origin, &ray))
                    Place(&state->marker, &contact, &normal, player->view);
            }
        }
    }
    if (state->wait == 0.0f && func_020FC0(player) && (flags.lo & 0x20) && (gadget->mode == 0 || gadget->mode == 5)) {
        Pad *pad = &player->pad;

        if (D_001950B4->scheme == 2 ? (pad->held & 0x2200) : (pad->held & 0x2000)) {
            if (!probed)
                target = func_047EA0(player, &direction, func_036DA0(player), &origin, count, &D_001C4E68, 11.5f);
            func_1361B0(gadget, target);
        }
    }
}
