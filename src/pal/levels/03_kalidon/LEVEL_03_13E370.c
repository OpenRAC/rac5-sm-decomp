/* RAC5 role
 * Symbol: func_13E370
 * Name: UpdateAgentsGlove
 * Kind: descriptive
 * Subsystem: Weapons / Agents glove
 * Confidence: high
 * Behavior: Per-frame update of the glove that throws agents. When the throw
 *   delay ends it builds the hand position, takes the direction to the landing
 *   point without its vertical part and creates the thrown agent with the
 *   speed that reaches the point. It then counts the reload time, and while
 *   the fire button is held with ammunition left it looks for a landing point
 *   and, on a new press, uses one round and starts the next throw.
 * Evidence: The class callback table names this function
 *   AgentsGlove::update. func_13CC30 creates the thrown object, func_069BE0
 *   finds the landing point with the settings D_003AC700, and func_0244F8 with
 *   gadget 5 gives the ammunition record. The mission byte set to 0x80 through
 *   D_0024BDB0 is not explained.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x13F660
 */

/* LEVEL_03.REL:0x13F660 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    unsigned int held;
    unsigned int changed;
} Pair;

typedef struct {
    char pad000[0xF8];
    int index;
    char pad0FC[4];
    short state;
    char pad102[0x9E8 - 0x102];
    unsigned char has_hand;
    char pad9E9[3];
    Vec3 hand;
    Vec3 hand_speed;
} Player;

typedef struct {
    Vec3 normal;
    short part;
    short flags;
    void *object;
    int kind;
    char pad18[0x10];
} Contact;

typedef struct {
    Player *player;
    Vec3 landing;
    int kind;
    float reload;
    Contact contact;
    float delay;
    char pad44;
    unsigned char found;
} State;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    char pad46[0x12];
    State *data;
} Object;

typedef struct {
    char pad00[0x40];
    int count;
} Ammo;

typedef struct {
    Vec3 offset;
    float drop;
    float gravity;
    float speed;
} Throw;

typedef struct {
    char pad00[4];
    unsigned int buttons;
} Pad;

typedef struct {
    char pad00[0x24];
    int layout;
} Settings;

typedef struct {
    char pad00[0xD];
    unsigned char alert;
} Mission;

extern Object *D_0025055C;
extern Vec3 D_00234998;
extern Throw D_003AC700;
extern Settings *D_0020C62C;
extern int D_002336F0;
extern Mission D_0024BDB0;

extern float sqrtf(float x);
extern Ammo *func_0244F8(int gadget, int index);
extern Pair func_039F10(void);
extern void func_038280(Player *player, int enable);
extern int func_0393A0(void);
extern void func_124060(Vec3 *out, Matrix *matrix, Vec3 *point);
extern void *func_13CC30(Matrix *source, Vec3 *position, Vec3 *front, float speed);
extern int func_07C8B0(Object *o, int slot);
extern int func_023A30(Player *player);
extern int func_1375E0(void);
extern Matrix *func_039650(Player *player);
extern int func_069508(Player *player);
extern int func_069BE0(Object *o, Matrix *basis, int straight, Vec3 *out, Contact *contact, Throw *settings, unsigned int key, int flags);
extern Pad *func_087CD0(int mask);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Scale(Vec3 *d, const Vec3 *s, float k)
{
    d->x = s->x * k;
    d->y = s->y * k;
    d->z = s->z * k;
}

static inline void Add(Vec3 *d, const Vec3 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *d, const Vec4 *v, float k)
{
    d->x += v->x * k;
    d->y += v->y * k;
    d->z += v->z * k;
}

static inline float Dot(const Vec3 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = sqrtf(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

void func_13E370(Object *o)
{
    State *state = o->data;
    Player *player = state->player;
    Ammo *ammo;
    Pair buttons;
    Object *body;

    buttons = (ammo = func_0244F8(5, player->index), func_039F10());
    body = D_0025055C;
    func_038280(player, 0);
    if (state->delay != 0.0f) {
        int action = func_0393A0();

        state->delay -= 1.0f;
        if (state->delay <= 0.0f || ((buttons.held & 0x20) && action != 0x1E && state->delay <= 2.0833755f)) {
            Vec3 point;
            Vec3 dir;
            float height;
            float distance;

            state->delay = 0.0f;
            if (player->has_hand) {
                Copy(&point, &player->hand);
                Scale(&dir, &player->hand_speed, 0.019999999552965164f);
                Add(&point, &dir);
            } else {
                func_124060(&point, &o->matrix, &D_00234998);
                if (player->state == 1)
                    point.y += 0.10000000149011612f;
            }
            Sub(&dir, &state->landing, &point);
            height = Dot(&dir, &body->matrix.up);
            AddScaled(&dir, &body->matrix.up, -height);
            distance = Normalize(&dir);
            if (height >= 0.0f)
                func_13CC30(&body->matrix, &point, &dir, D_003AC700.speed);
            else {
                float speed = distance / sqrtf(height * -2.0f / D_003AC700.gravity);

                func_13CC30(&body->matrix, &point, &dir, speed);
            }
        }
    }
    if (state->reload != 0.0f) {
        state->reload -= 1.0f;
        if (state->reload < 0.0f)
            state->reload = 0.0f;
    }
    if (state->kind == 4 && func_07C8B0(o, 0))
        o->state = 0;
    if (state->reload == 0.0f && func_023A30(player) && (buttons.held & 0x20) && func_1375E0()) {
        Matrix *basis = func_039650(state->player);

        state->found = func_069BE0(o, basis, func_069508(player), &state->landing, &state->contact, &D_003AC700, 0x90ADE4EB, 0);
        if (state->found && (o->state == 0 || o->state == 5)) {
            int mission;
            unsigned int pressed = func_087CD0(2)->buttons;

            if (D_0020C62C->layout == 2 ? pressed & 0x2200 : pressed & 0x2000) {
                ammo->count--;
                state->reload = (90.00179290771484f / STEP);
                state->delay = 9.583525f;
                o->state = 5;
                mission = D_002336F0;
                state->found = 0;
                if (mission == 9 && (unsigned int)(D_0024BDB0.alert - 1) < 0x3F)
                    D_0024BDB0.alert = 0x80;
            }
        }
    }
}
