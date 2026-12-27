/* RAC5 role
 * Symbol: func_160560
 * Name: BlitzGun_Update
 * Kind: descriptive
 * Subsystem: Weapons / Blitz gun
 * Confidence: high
 * Behavior: Runs one frame of the blitz gun. It finds the muzzle position,
 *   counts down the wait time, keeps a target locked while the aim button is
 *   held and marks it, and starts or continues a charge while the fire button
 *   is held when the upgrade for it is owned. When the shot delay ends it hits
 *   what lies in the cone, spawns the missing shots of the burst in random
 *   directions, adds four smoke particles and three flares at the muzzle and
 *   sets the muzzle light.
 * Evidence: The class table names this slot BlitzGun::update. func_051D68
 *   searches the target, func_025518 tests the upgrades of weapon 3,
 *   func_161548 uses one round, func_161698 returns a number of hits,
 *   func_162568 spawns a shot and func_1623A8 fades the light. The names of
 *   upgrades 4, 5 and 6 are inferred from what they change here.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x161870
 */

/* LEVEL_08.REL:0x161870 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad_00[0x14];
    unsigned int buttons;
} Input;

typedef struct {
    char pad_00[0xC0];
    Input input;
    char pad_D8[0x20];
    int slot;
    char pad_FC[4];
    short mode;
    char pad_102[0x85E];
    unsigned long flags;
    char pad_968[0x80];
    unsigned char has_muzzle;
    char pad_9E9[3];
    Vec3 muzzle;
    Vec3 velocity;
} Player;

typedef struct {
    char pad_00[0x3F];
    unsigned char kind;
} Model;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Model *model;
    char pad_44[0x20];
    unsigned int flags;
} Target;

typedef struct {
    char pad_00[0x3C];
    int level;
    int ammo;
} WeaponSlot;

typedef struct {
    int id;
    float previous;
    float current;
    Vec3 position;
    unsigned int flags;
} Flash;

typedef struct {
    Player *player;
    float timer;
    int animation;
    float delay;
    Target *target;
    unsigned char locked;
    char pad_15[3];
    char marker[0x28];
    float charge;
    void *sound;
    Flash flash;
} GunData;

typedef struct {
    Matrix matrix;
    char pad_40[5];
    unsigned char state;
    char pad_46[0x12];
    GunData *data;
} Moby;

typedef struct {
    char pad_00[0x14];
    float values[4];
} Sound;

typedef struct {
    char pad_00[0x24];
    int mode;
} Game;

typedef struct {
    unsigned int inner;
    unsigned int middle;
    unsigned int outer;
} FlashColors;

extern Game *D_0023CB2C;
extern unsigned char D_0023D4F0;
extern Vec3 D_002504A8;
extern struct {
    Sound *sound;
} D_002504C4;
extern char D_00261AF8[];
extern char D_00267130[];
extern float D_00267158[];
extern FlashColors D_00267178[];
extern float D_003E0DC8;

extern int rand(void);
extern float sqrtf(float x);
extern void *memset(void *p, int c, unsigned int n);
extern float func_0013D8(void);
extern void func_003718(int a, float x, float y, int b);
extern void func_003748(int a, float x, float y, int b);
extern void func_003A58(Vec3 *position, int a, float x, float y);
extern void func_012550(Vec4 *origin, float inner, float outer, float force, float low, float high);
extern int func_0243E0(Player *player);
extern WeaponSlot *func_024EA8(int weapon, int slot);
extern int func_025518(int weapon, int upgrade, int slot);
extern int func_025720(int weapon, int slot);
extern Matrix *func_040568(Player *player);
extern void func_040F08(Player *player);
extern Target *func_051D68(Player *player, Vec4 *direction, Matrix *matrix, Vec3 *muzzle, int alive, char *config, float range);
extern int func_0703C8(Player *player);
extern void func_0703F0(Player *player);
extern void func_07FBB8(char *marker, int enabled, Target *target, int mode);
extern void func_07FE28(char *marker, Vec4 *position, int a, int b);
extern int func_084A40(Moby *moby, int a);
extern void func_084C98(Moby *moby, unsigned int animation, float blend, int a, int b, float start);
extern void func_088720(Target *target, Vec4 *out, int follow, int drift);
extern void func_088940(Moby *moby, Sound *sound, void **handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern void func_088AA8(void *sound);
extern void func_0E7AC8(int kind, const Vec3 *center, int from, int to, int texture, float radius, float speed,
                        float size, float fade, float angle);
extern void func_0EFC18(int blend, const void *position, const void *velocity, float size, float growth, float life, float fade,
                        float turn, float spin, unsigned int color, float alpha, int layer, int texture, float drag, int a, int b, int c,
                        unsigned int tint);
extern void func_137390(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_161548(Moby *moby);
extern int func_161698(Moby *moby, Vec3 *muzzle, Vec4 *direction, int damage, float range, float width, float scale, int a);
extern void func_1623A8(Flash *flash);
extern void *func_162568(Moby *moby, Vec3 *muzzle, Vec3 *direction, float range, int bank);
extern unsigned int func_233E00(float value) __attribute__((const));

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline Vec3 *AsVec3(void *v)
{
    return (Vec3 *)v;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

static inline void Add(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static inline void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static inline void Clear(void *p, unsigned int size)
{
    memset(p, 0, size);
}

static inline void Cross(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void NormalizeFlat(Vec4 *v)
{
    float scale = v->x * v->x + v->y * v->y;

    if (scale < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(scale);
    v->x = scale * v->x;
    v->y = scale * v->y;
}

static inline void Multiply(Vec3 *out, float scale, const Vec3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static inline void SetFlat(Vec4 *v, float x, float y)
{
    v->x = x;
    v->y = y;
}

static inline void CountDown(float *timer, float dt)
{
    *timer -= dt;
    if (*timer < 0.0f)
        *timer = 0.0f;
}

static inline float RandomRange(float low, float span)
{
    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static inline float RandomSide(void)
{
    return (float)rand() * 4.6566122e-10f - 0.5f;
}

static inline const unsigned int *MaxRef(const unsigned int *x, const unsigned int *y)
{
    return *x > *y ? x : y;
}

static inline unsigned int Max(unsigned int a, unsigned int b)
{
    return *MaxRef(&a, &b);
}

static inline int UsesScheme(int scheme)
{
    return D_0023CB2C->mode == scheme;
}

static inline int LockHeld(const Input *input)
{
    if (UsesScheme(2)) {
        if (input->buttons & 0x40000)
            return 1;
        return 0;
    }
    if (input->buttons & 0xC00)
        return 1;
    return 0;
}

/* Buttons that count as fire: control scheme 2 adds a second one. */
#define FIRE_HELD(input) (D_0023CB2C->mode == 2 ? (input)->buttons & 0x2200 : (input)->buttons & 0x2000)

static inline int Kind(unsigned int index)
{
    if (index < 2)
        return 1;
    return 3;
}

static inline void Spawn(int blend, const void *position, const void *velocity, float size, float growth, float life, float fade, float turn, float spin, unsigned int color, int layer, int texture, unsigned int tint)
{
    func_0EFC18(blend, position, velocity, size, growth, life, fade, turn, spin, color, D_003E0DC8, layer, texture, 0.0f, 1, 0, 0, tint);
}

static inline void AddFlare(const Vec3 *position, float size, float turn, unsigned int color, int texture)
{
    func_0EFC18(0, position, D_00261AF8, size, 0.0f, 3.3333998f, 1.6666999f, turn, -0.5f, color, 1.0f, 1, texture, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

static inline void PlaySound(Moby *moby, Sound *sound, void **handle)
{
    if (sound)
        func_088940(moby, sound, handle, 0, 0, 0, 0, 1, sound->values[0], sound->values[1], sound->values[2], sound->values[3]);
}

void func_160560(Moby *moby, float dt)
{
    GunData *data = moby->data;
    Player *player = data->player;
    WeaponSlot *slot = func_024EA8(3, player->slot);
    int alive = func_0703C8(player);
    Matrix *view = func_040568(player);
    Matrix matrix;
    Vec3 muzzle;
    Vec4 direction;
    Vec4 point;
    Vec4 offset;
    Vec3 side;
    Vec3 shot;
    Input *input;
    int aiming;
    int fire;
    float scale;
    float range;
    float width;
    int damage;

    CopyMatrix(&matrix, &moby->matrix);
    Normalize((Vec3 *)&matrix.forward);
    Normalize((Vec3 *)&matrix.right);
    Normalize((Vec3 *)&matrix.up);
    func_040F08(player);
    if (player->has_muzzle) {
        Copy(&muzzle, &player->muzzle);
        Scale((Vec3 *)&point, &player->velocity, 0.02f);
        Add(&muzzle, (Vec3 *)&point);
    } else {
        func_137390(&muzzle, &matrix, &D_002504A8);
    }
    Copy4(&direction, &func_040568(player)->forward);

    CountDown(&data->timer, dt);
    if (data->animation == 3 && func_084A40(moby, 0)) {
        moby->state = 0;
        data->animation = 0;
        func_084C98(moby, 0, 0.1f, 0, 1, 0.0f);
    }

    input = &player->input;
    fire = 0;
    aiming = LockHeld(input);
    if (func_025518(3, 6, player->slot) && aiming && player->mode != 0x1F) {
        if (data->locked) {
            if ((data->target->flags & 0x40F) != 1) {
                Target *target = func_051D68(player, &direction, func_040568(player), &muzzle, alive, D_00267130, D_00267158[slot->level] * 12.0f);

                if (target && target->model->kind == 1) {
                    data->target = target;
                    data->locked = 1;
                } else {
                    data->target = 0;
                    data->locked = 0;
                }
            }
        } else {
            Target *target = func_051D68(player, &direction, func_040568(player), &muzzle, alive, D_00267130, D_00267158[slot->level] * 12.0f);

            if (target && target->model->kind == 1) {
                data->target = target;
                data->locked = 1;
            }
        }
    } else {
        data->target = 0;
        data->locked = 0;
    }

    if ((D_0023D4F0 ^ 1) != 0 && data->locked && data->target) {
        func_003718(100, 5.0f, 1.0f, 2);
        func_003748(100, 1.14f, 1.0f, 2);
        func_003A58(&data->target->position, 0, 1.0f, -func_0013D8());
        func_088720(data->target, &point, 1, 0);
        func_0703F0(data->player);
        func_07FBB8(data->marker, 1, data->target, 1);
        func_07FE28(data->marker, &point, 0, 0);
    }

    if (data->timer == 0.0f && (player->flags & 0x2000000000UL) && func_0243E0(player) && moby->state == 0 && data->charge == 0.0f) {
        if (FIRE_HELD(input)) {
            if (func_025518(3, 5, player->slot)) {
                data->charge = 0.1f;
                PlaySound(moby, D_002504C4.sound, &data->sound);
            } else {
                fire = 1;
            }
        }
    }

    scale = 1.0f;
    if (func_025518(3, 5, player->slot))
        scale = 2.0f;
    if (data->charge != 0.0f && data->delay == 0.0f) {
        if (FIRE_HELD(input)) {
            if (func_025518(3, 5, player->slot) && data->charge < 7.0f) {
                data->charge += 0.16f;
                func_0E7AC8(1, &muzzle, 0xFF2080FF, -1, 7, 1.5f, 4.2f, 0.075f, -0.012f, 0.0f);
            }
        } else {
            fire = 1;
        }
    }
    range = D_00267158[slot->level] * 12.0f + data->charge;
    scale += data->charge * 0.14285715f * 2.0f;
    width = 6.0f;
    if (func_025518(3, 4, player->slot))
        width = 10.5f;
    damage = slot->level + 0x39;
    if (fire)
        func_161548(moby);

    if (data->delay != 0.0f) {
        int bank = func_025720(3, data->player->slot);

        data->delay -= 1.0f;
        if (data->delay <= 0.0f) {
            unsigned int shots;
            unsigned int count;
            unsigned char i;
            unsigned int j;
            int hits;

            data->delay = 0.0f;
            if (data->sound)
                func_088AA8(data->sound);
            func_012550(&moby->matrix.position, 25.0f, 144.0f, 0.0f, 20.0f, 20.0f);
            hits = func_161698(moby, &muzzle, &direction, damage, range, width, scale, 1);
            shots = func_233E00(data->charge) + 8;
            count = Max(shots - hits, 0);
            for (i = 0; i < count; i++) {
                data->charge = 0.0f;
                SetFlat(&point, RandomSide(), RandomSide());
                NormalizeFlat(&point);
                if (point.x < 0.0f)
                    point.x = -point.x;
                Multiply((Vec3 *)&offset, point.x * width * 0.5f, (Vec3 *)&view->up);
                Cross(&side, &direction, &view->up);
                Scale(&side, &side, point.y * width * 0.5f);
                shot.x = range * direction.x + offset.x + side.x;
                shot.y = range * direction.y + offset.y + side.y;
                shot.z = range * direction.z + offset.z + side.z;
                Normalize(&shot);
                func_162568(moby, &muzzle, &shot, range, bank);
            }
            for (j = 0; j < 4; j++) {
                float size;
                float life;

                point.x = muzzle.x + RandomRange(-0.2f, 0.4f);
                point.y = muzzle.y + RandomRange(-0.2f, 0.4f);
                point.z = muzzle.z + RandomRange(-0.2f, 0.4f);
                size = RandomRange(0.75f, 1.25f);
                life = RandomRange(20.833748f, 8.333502f);
                memset(AsVec3(&offset), 0, sizeof(offset));
                offset.y = 0.06f;
                Spawn(1, AsVec3(&point), AsVec3(&offset), size, 0.0f, life, life - 6.6667995f, 0.024f, 0.012f, 0x80808080, Kind(j), 0xB, 0xFFFFFFFF);
            }
            AddFlare(AsVec3(&muzzle), 7.5f, (0.5f * STEP), D_00267178[bank].inner, 0x34);
            AddFlare(AsVec3(&muzzle), 6.0f, -(0.5f * STEP), D_00267178[bank].middle, 0x25);
            AddFlare(AsVec3(&muzzle), 5.0f, (0.20000002f * STEP), D_00267178[bank].outer, 0x34);
            data->flash.flags |= 1;
            Copy(&data->flash.position, &muzzle);
            data->flash.current = 50.0f;
        }
    }
    func_1623A8(&data->flash);
}
