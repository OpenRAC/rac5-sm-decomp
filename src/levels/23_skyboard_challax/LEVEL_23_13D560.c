/* RAC5 role
 * Symbol: func_13D560
 * Name: UpdateRaceGate
 * Kind: inferred
 * Subsystem: Skyboard race / Gates
 * Confidence: medium
 * Behavior: Per-frame update of a gate object. It stores the distance to the
 *   player object D_002025C0 and runs down a timer; while that timer is
 *   positive nothing else happens. Then it looks up to four racers from
 *   D_001DBE24 and splits the offset to each into the part along the gate's
 *   forward axis and the rest. A racer within 0.5 of the plane and inside ten
 *   times the radius counts as a pass: close to the partner gate it can
 *   restart the 15-step timer, otherwise a value is set to 180 and, for the
 *   current racer, func_059038 runs and a sound is played through func_077DD0.
 * Evidence: func_077DD0 is accepted as the start of a positional sound for
 *   an object and func_17DEC0 returns the entry of a four-slot table. Race
 *   gate is inferred from the plane and radius test in the skyboard module.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x13D560; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x13D560 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object Object;

typedef struct {
    char pad00[0x70];
    Object *partner;
    char pad74[0x8C - 0x74];
    float radius;
    float timer;
    float highlight;
    char pad98[8];
    float playerDistance;
} State;

struct Object {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 pos;
    char pad3C[0x54 - 0x3C];
    unsigned char *info;
    State *state;
};

typedef struct {
    char pad00[0x14];
    float a, b, c, d;
} Sound;

typedef struct {
    char pad00[0x118];
    Sound *gateSound;
} SoundTable;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Player;

extern Player D_002025C0;
extern SoundTable D_00363498;
extern Object *D_001DBE24;

extern float sqrtf(float);
extern int func_17DE80(Object *track);
extern int func_17DEC0(int track, unsigned int index);
extern int func_05B988(void);
extern void func_059038(void);
extern void func_077DD0(Object *o, Sound *sound, int a, int b, int c, int d, int e, int f, float x, float y, float z, float w);

static __inline__ Player *GetPlayer(void)
{
    return &D_002025C0;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Distance2(const Vec3 *a, const Vec3 *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_13D560(Object *o)
{
    State *state;
    unsigned char *info;
    Player *player;
    int current;
    int i;

    if (o == 0)
        return;
    info = o->info;
    state = o->state;
    player = GetPlayer();
    if (info == 0 || state == 0 || player == 0)
        return;
    state->playerDistance = sqrtf(Distance2(&o->pos, &player->pos));
    if (state->timer > 0.0f) {
        state->timer -= 1.0f;
        if (state->timer > 0.0f)
            return;
        state->timer = 0.0f;
    }
    if (D_001DBE24 == 0)
        return;
    current = func_17DE80(D_001DBE24);
    for (i = 0; i < 4; i++) {
        Object *racer = (Object *)func_17DEC0((int)D_001DBE24, i & 0xFF);

        if (racer != 0) {
            Vec3 delta;
            Vec3 along;
            Vec3 away;
            float distance;

            Subtract(&delta, &racer->pos, &o->pos);
            if (i == current)
                delta.y += 0.75f;
            {
                float k = Dot(&o->forward, &delta) / Dot(&o->forward, &o->forward);

                Scale(&along, &o->forward, k);
            }
            Subtract(&away, &delta, &along);
            if (sqrtf(Dot(&along, &along)) > 0.5f)
                continue;
            distance = Length(&away);
            if (distance > state->radius * 10.0f)
                continue;
            if (state->partner != 0 && state->partner->state != 0 && distance < state->partner->state->radius * 4.0f) {
                if (info[0xD] != 0 && state->timer <= 0.0f)
                    state->timer = 15.0f;
            } else {
                if (func_05B988() && i == current) {
                    func_059038();
                    if (D_00363498.gateSound != 0)
                        func_077DD0(o, D_00363498.gateSound, 0, 0, 0, 0, 0, 1, D_00363498.gateSound->a, D_00363498.gateSound->b, D_00363498.gateSound->c, D_00363498.gateSound->d);
                }
                state->highlight = 180.0f;
            }
        }
    }
}
