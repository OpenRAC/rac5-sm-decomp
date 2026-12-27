/* RAC5 role
 * Symbol: func_135A40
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
 *   AgentsGlove::update. func_134300 creates the thrown object, func_064898
 *   finds the landing point with the settings D_0035D740, and func_022400 with
 *   gadget 5 gives the ammunition record. The mission byte set to 0x80 through
 *   D_001FCE30 is not explained.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x136CC8
 */

/* LEVEL_24.REL:0x136CC8 */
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

extern Object *D_002015DC;
extern Vec3 D_001EC6B8;
extern Throw D_0035D740;
extern Settings *D_001C4C2C;
extern int D_001EB570;
extern Mission D_001FCE30;

extern float sqrtf(float x);
extern Ammo *func_022400(int gadget, int index);
extern Pair func_034DC8(void);
extern void func_033138(Player *player, int enable);
extern int func_034258(void);
extern void func_11BA10(Vec3 *out, Matrix *matrix, Vec3 *point);
extern void *func_134300(Matrix *source, Vec3 *position, Vec3 *front, float speed);
extern int func_0771B0(Object *o, int slot);
extern int func_021A40(Player *player);
extern int func_12ECB0(void);
extern Matrix *func_034508(Player *player);
extern int func_0641D0(Player *player);
extern int func_064898(Object *o, Matrix *basis, int straight, Vec3 *out, Contact *contact, Throw *settings, unsigned int key, int flags);
extern Pad *func_081118(int mask);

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

void func_135A40(Object *o)
{
    State *state = o->data;
    Player *player = state->player;
    Ammo *ammo;
    Pair buttons;
    Object *body;

    buttons = (ammo = func_022400(5, player->index), func_034DC8());
    body = D_002015DC;
    func_033138(player, 0);
    if (state->delay != 0.0f) {
        int action = func_034258();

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
                func_11BA10(&point, &o->matrix, &D_001EC6B8);
                if (player->state == 1)
                    point.y += 0.10000000149011612f;
            }
            Sub(&dir, &state->landing, &point);
            height = Dot(&dir, &body->matrix.up);
            AddScaled(&dir, &body->matrix.up, -height);
            distance = Normalize(&dir);
            if (height >= 0.0f)
                func_134300(&body->matrix, &point, &dir, D_0035D740.speed);
            else {
                float speed = distance / sqrtf(height * -2.0f / D_0035D740.gravity);

                func_134300(&body->matrix, &point, &dir, speed);
            }
        }
    }
    if (state->reload != 0.0f) {
        state->reload -= 1.0f;
        if (state->reload < 0.0f)
            state->reload = 0.0f;
    }
    if (state->kind == 4 && func_0771B0(o, 0))
        o->state = 0;
    if (state->reload == 0.0f && func_021A40(player) && (buttons.held & 0x20) && func_12ECB0()) {
        Matrix *basis = func_034508(state->player);

        state->found = func_064898(o, basis, func_0641D0(player), &state->landing, &state->contact, &D_0035D740, 0x90ADE4EB, 0);
        if (state->found && (o->state == 0 || o->state == 5)) {
            int mission;
            unsigned int pressed = func_081118(2)->buttons;

            if (D_001C4C2C->layout == 2 ? pressed & 0x2200 : pressed & 0x2000) {
                ammo->count--;
                state->reload = (90.00179290771484f / STEP);
                state->delay = 9.583525f;
                o->state = 5;
                mission = D_001EB570;
                state->found = 0;
                if (mission == 9 && (unsigned int)(D_001FCE30.alert - 1) < 0x3F)
                    D_001FCE30.alert = 0x80;
            }
        }
    }
}
