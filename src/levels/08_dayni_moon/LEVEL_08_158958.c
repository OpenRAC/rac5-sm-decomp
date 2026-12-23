/* RAC5 role
 * Symbol: func_158958
 * Name: BeeMineGlove_ThrowHandler
 * Kind: inferred
 * Subsystem: Weapons / Bee mine glove
 * Confidence: high
 * Behavior: Releases the thrown object when the throw byte of the glove is
 *   1. It takes the start point from the player, moved by a fiftieth of a
 *   second of hand speed, or from joint 4 with fixed offsets. It then removes
 *   the vertical part from the direction to the landing point, computes the
 *   speed that reaches the point under the gravity of the throw settings, or
 *   uses the fixed speed when the point is not below, creates the projectile
 *   and clears the byte. Returns nothing.
 * Evidence: LEVEL_01:146130, the activate callback of BeeMineGlove in the
 *   class table, stores a pointer to this body as a handler. func_155E10 is
 *   the accepted creation of the thrown projectile. The accepted
 *   LEVEL_01:13FF60 does the same computation for the agents glove.
 *   LEVEL_01:1468F8 fills the settings D_003E0D40. That the byte at 0x46 is
 *   set by an animation event is a guess.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x158958; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x158958 */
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
    Vec3 offset;
    float drop;
    float gravity;
    float speed;
} Throw;

typedef struct {
    Matrix matrix;
} Body;

typedef struct {
    char pad000[0x100];
    short state;
    char pad102[0x59C - 0x102];
    Body *body;
    char pad5A0[0x9E8 - 0x5A0];
    unsigned char has_hand;
    char pad9E9[3];
    Vec3 hand;
    Vec3 hand_speed;
} Player;

typedef struct {
    Player *player;
    Vec3 landing;
} State;

typedef struct {
    char pad00[0x46];
    unsigned char throwing;
    char pad47[0x11];
    State *data;
} Object;

extern Throw D_003E0D40;

extern float sqrtf(float x);
extern float func_084F28(Object *o, Matrix *out, int joint);
extern void *func_155E10(Player *player, Matrix *source, Vec4 *position, Vec3 *front, float speed);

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

static inline void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

void func_158958(Object *o)
{
    if (o->throwing == 1) {
        State *state = o->data;
        Player *player = state->player;
        Body *body = player->body;
        Matrix joint;
        Vec4 point;
        Vec3 dir;
        float height;
        float distance;

        func_084F28(o, &joint, 4);
        if (player->has_hand) {
            Copy((Vec3 *)&point, &player->hand);
            Scale(&dir, &player->hand_speed, 0.02f);
            Add((Vec3 *)&point, &dir);
        } else {
            Copy4(&point, &joint.position);
            AddScaled((Vec3 *)&point, &joint.forward, -0.1f);
            AddScaled((Vec3 *)&point, &joint.right, 0.4f);
            if (player->state == 1)
                point.y += 0.1f;
        }
        Sub(&dir, &state->landing, (Vec3 *)&point);
        height = Dot(&dir, &body->matrix.up);
        AddScaled(&dir, &body->matrix.up, -height);
        distance = Normalize(&dir);
        if (height >= 0.0f)
            func_155E10(player, &body->matrix, &point, &dir, D_003E0D40.speed);
        else {
            float speed = distance / sqrtf(height * -4.0f / D_003E0D40.gravity);

            func_155E10(player, &body->matrix, &point, &dir, speed);
        }
        o->throwing = 0;
    }
}
