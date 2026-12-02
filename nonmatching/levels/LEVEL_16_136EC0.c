/* Updates the countdown and draws the probe at the first usable contact,
   then runs the action when the player's state permits it. */
typedef struct {
    char bytes[0x54];
} Cell;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int flags;
    int second;
} PlayerFlags;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x24];
    Vec3 direction;
    char pad6C[0x68];
    unsigned int status;
    char padD8[0x1C];
    int view;
    int column;
} Player;

typedef struct {
    char pad00[0x10];
    Vec3 direction;
    char pad1C[0x14];
    Vec3 position;
} ProbeObject;

typedef struct {
    char pad00[4];
    float angle1, angle2;
    char pad0C[0x10];
    int shape1, shape2;
} ProbeShape;

typedef struct {
    Player *player;
    char pad04[0xC];
    int mode;
    float countdown, cooldown;
    ProbeShape shape;
} ObjectState;

typedef struct {
    char pad00[0x45];
    unsigned char mode, triggered;
    char pad47[0x11];
    ObjectState *state;
} Object;

typedef struct {
    char pad00[0x24];
    int mode;
} Session;

typedef struct {
    Vec3 normal;
    char pad0C[4];
    unsigned int flags, detail;
} ProbeHit;

extern Cell *func_0220C8(unsigned int, int);
extern PlayerFlags func_037C00(Player *);
extern void func_0363B0(void *, int);
extern short func_037298(Player *);
extern int func_06FB50(Object *, int);
extern int func_021640(Player *);
extern char *func_037450(Player *);
extern int func_05D640(char *);
extern ProbeObject *func_048640(Player *, Vec3 *, char *, Vec3 *, int,
                                 const void *, float);
extern unsigned char func_01E6E8(float *, ProbeHit *, Vec3 *, int, int,
                                  ProbeObject *, float);
extern void func_0692B0(ProbeShape *, int, ProbeObject *, int);
extern void func_069708(float, ProbeShape *, Vec3 *, Vec3 *, int);
extern int func_069948(Vec3 *, Vec3 *, Vec3 *, Vec3 *);
extern void func_137650(Object *, ProbeObject *);
extern Session *D_001A1AB4;
extern const char D_001D1CE8[];
extern float D_001DE404, D_001C42D8;

static __inline__ void add_scaled(Vec3 *a, const Vec3 *b, float scale)
{
    a->x += b->x * scale;
    a->y += b->y * scale;
    a->z += b->z * scale;
}

void func_136EC0(Object *object, float dt)
{
    Player *player = object->state->player;
    ObjectState *state;
    PlayerFlags flags;
    int query_mode, probed = 0;
    ProbeObject *target = 0;
    Vec3 direction, origin;

    func_0363B0(player, 0);
    state = object->state;
    func_0220C8(4, player->column);
    flags = func_037C00(player);
    query_mode = func_05D640((char *)player);

    if (state->cooldown != 0.0f) {
        short action;

        state->cooldown = state->countdown - dt;
        action = func_037298(player);
        if (state->cooldown <= 0.0f ||
            ((flags.flags & 0x20) && action != 30 &&
             state->cooldown <= -0.05000102519989014f)) {
            state->cooldown = 0.0f;
            object->triggered = 1;
        }
    }

    state->countdown -= dt;
    if (state->countdown < 0.0f)
        state->countdown = 0.0f;
    if (state->mode == 4 && func_06FB50(object, 0))
        object->mode = 0;

    direction = *(const Vec3 *)(func_037450(player) + 0x20);
    origin = player->position;
    origin.y += 1.0f;

    if (state->countdown == 0.0f) {
        Vec3 contact, normal;

        probed = 1;
        target = func_048640(player, &direction, func_037450(player), &origin,
                             query_mode, D_001D1CE8, 11.5f);
        if (target != 0) {
            ProbeHit hit;
            float distance = 0.0f;
            Vec3 tip = target->position;

            hit.flags = 0;
            hit.detail = 0;
            add_scaled(&tip, &target->direction, 1.0f);
            if (func_01E6E8(&distance, &hit, &tip, 8, 0, target,
                             tip.y - D_001DE404)) {
                float len_squared = hit.normal.x * hit.normal.x
                                  + hit.normal.y * hit.normal.y
                                  + hit.normal.z * hit.normal.z;

                if (!(__builtin_fabsf(len_squared) <= 0.00001f)) {
                    add_scaled(&tip, &target->direction, -distance);
                    func_0692B0(&state->shape, 1, target, 1);
                    func_069708(D_001C42D8, &state->shape, &tip,
                                &hit.normal, player->view - 1);
                }
            }
        } else {
            Vec3 ray;

            ray.x = direction.x * 11.5f;
            ray.y = direction.y * 11.5f + 2.0f;
            ray.z = direction.z * 11.5f;
            func_0692B0(&state->shape, 0, 0, 1);
            if (func_069948(&contact, &normal, &origin, &ray)) {
                func_069708(D_001C42D8, &state->shape, &contact, &normal, player->view - 1);
            } else {
                add_scaled(&origin, &ray, 1.0f);
                ray.x = 0.0f;
                ray.y = -10.0f;
                ray.z = 0.0f;
                if (func_069948(&contact, &normal, &origin, &ray))
                    func_069708(D_001C42D8, &state->shape, &contact, &normal, player->view - 1);
            }
        }
    }

    if (state->countdown == 0.0f && func_021640(player) && (flags.flags & 0x20) &&
        (object->mode == 0 || object->mode == 5) &&
        (player->status & (D_001A1AB4->mode == 2 ? 0x2200 : 0x2000))) {
        if (!probed)
            target = func_048640(player, &direction, func_037450(player), &origin,
                                 query_mode, D_001D1CE8, 11.5f);
        func_137650(object, target);
    }
}

/* USA LEVEL_16 links 1380 of 1396 bytes with pinned.
   347 differing words, first at +0x0.
   Reconcile the mixed GPR/FPR declaration with 048640 and 047C18 before
   trying a source shared between placements. Confirm the single-player
   variants' call roles. */
