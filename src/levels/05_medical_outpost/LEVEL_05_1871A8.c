/* RAC5 role
 * Symbol: func_1871A8
 * Name: Lvl05MiniBossUpdate
 * Kind: descriptive
 * Subsystem: Moby classes / Lvl05MiniBoss
 * Confidence: high
 * Behavior: Per-frame update of the level 5 mini boss. In mode 6 it draws
 *   ten sparks along the path of each hand since the last frame and stores the
 *   hand positions. In mode 10 it hurts the player who is near one of two
 *   joints late in the animation. In every mode but 11 it hurts a player who
 *   touches it, moves an attached object to a joint and draws a glow at two
 *   joints for each active view. In mode 11 it once claims a particle table,
 *   starts 150 particles at random joints and places a prop four units before
 *   the player.
 * Evidence: It reads the mode at 0x45 and the phase at 0x46 of the same
 *   object as the neighbouring Lvl05MiniBoss functions. func_07A738 returns
 *   joint positions, func_0F5C58 emits particles, func_187D88 is the accepted
 *   routine that hurts the player, func_183220 starts one particle of 0x48
 *   bytes and D_00220E40 is the player object.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1871A8; one complete USA placement
 */

/* LEVEL_05.REL:0x1871A8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float f00, f04, f08;
    float f0C;
    float f10, f14, f18;
    float f1C;
    float f20, f24, f28;
    float f2C;
    Vec3 position;
    float f3C;
} Frame;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x28];
    int flags;
} Object;

typedef struct {
    int pad00[2];
    Object *prop;
} Config;

typedef struct {
    char pad00[0x20];
    Vec3 left;
    Vec3 right;
    Object *attached;
    int pad3C;
    int slot;
} State;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[9];
    unsigned char mode;
    unsigned char phase;
    char pad47[0x0D];
    Config *config;
    State *state;
    char pad5C[8];
    unsigned int flags;
} Boss;

typedef struct {
    Vec3 position;
    float radius_low;
    float radius_high;
    void *type;
    void *tag;
} Emitter;

typedef struct {
    char pad00[0x48];
} Particle;

typedef struct RenderContext RenderContext;

extern unsigned int D_001E57F4;
extern int D_001F77F0;
extern int D_001F77F4;
extern int D_00211120[];
extern char D_00211128[];
extern Object D_00220E40;
extern float D_0038E2B0;
extern char D_0038E2E0[];

extern int rand(void);
extern float sqrtf(float x);
extern float func_07A118(Boss *boss);
extern int func_07A520(Boss *boss);
extern float func_07A658(Boss *boss, Frame *out, int joint);
extern void func_07A738(Boss *boss, Vec3 *out, int joint);
extern RenderContext *func_096988(unsigned int index, int mode);
extern void func_097E20(RenderContext *context, const Vec3 *position, int texture, float width, float height, unsigned int color, int bias);
extern void func_0F5C58(int stream, Emitter *emitter, int count, float age, float interval);
extern void func_13F108(Object *object, const Object *source);
extern void func_182DB0(Object *attached);
extern void func_183220(Particle *particle, const Vec3 *position);
extern void func_1850A8(Boss *boss, int *index);
extern Particle *func_185108(int index);
extern int func_187AA8(Boss *boss, int joint);
extern void func_187D88(Boss *boss);

static __inline__ const Vec3 *GetPosition(const Object *object)
{
    return &object->position;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.3841858e-7f)
        return 0.0f;
    length = sqrtf(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ float FlatDistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static __inline__ void DrawGlow(const Vec3 *position, int texture)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        if (D_001E57F4 & (1 << i))
            func_097E20(func_096988(i, 0), position, texture, 2.0f, 2.0f, 0xFF0000FF, 0xC8);
    }
}

void func_1871A8(Boss *boss)
{
    Vec3 point;
    Vec3 direction;
    Emitter emitter;
    Frame frame;
    int index;
    State *state = boss->state;
    Config *config = boss->config;

    if (boss->mode != 11) {
        if (boss->mode == 6) {
            if (boss->phase == 1) {
                float length;
                float share;
                unsigned int i;

                func_07A738(boss, &point, 0x4F);
                Subtract(&direction, &point, &state->left);
                length = Normalize(&direction);
                emitter.radius_low = 0.0f;
                emitter.radius_high = 0.1f;
                emitter.tag = D_0038E2E0;
                emitter.type = D_00211128;
                share = 0.0f;
                for (i = 0; i < 10; i++) {
                    AddScaled(&emitter.position, &state->left, &direction, share * length);
                    func_0F5C58(D_001F77F0, &emitter, 1, 0.0f, 0.0f);
                    share += 0.1f;
                }
                func_07A738(boss, &point, 0x54);
                Subtract(&direction, &point, &state->right);
                length = Normalize(&direction);
                emitter.radius_low = 0.0f;
                emitter.radius_high = 0.1f;
                emitter.tag = D_0038E2E0;
                emitter.type = D_00211128;
                share = 0.0f;
                for (i = 0; i < 10; i++) {
                    AddScaled(&emitter.position, &state->right, &direction, share * length);
                    func_0F5C58(D_001F77F0, &emitter, 1, 0.0f, 0.0f);
                    share += 0.1f;
                }
            }
            func_07A738(boss, &state->left, 0x4F);
            func_07A738(boss, &state->right, 0x54);
        } else if (boss->mode == 10) {
            if (boss->phase == 1 && func_07A118(boss) >= 0.8333333f) {
                float range = D_0038E2B0;
                unsigned int i;

                for (i = 0; i < 2; i++) {
                    func_07A738(boss, &point, D_00211120[i]);
                    if (DistanceSquared(&point, GetPosition(&D_00220E40)) <= range)
                        func_187D88(boss);
                }
            }
        }
        if (FlatDistanceSquared(GetPosition(&D_00220E40), &boss->position) <= 256.0f && !func_187AA8(boss, 0x54) && !func_187AA8(boss, 0x4F)
            && FlatDistanceSquared(GetPosition(&D_00220E40), &boss->position) <= 42.25f && boss->position.y - GetPosition(&D_00220E40)->y < 1.0f)
            func_187D88(boss);
        if (state->attached != 0) {
            Object *attached = state->attached;
            Vec3 *position = &attached->position;

            func_07A658(boss, &frame, 0x3D);
            Copy(position, &frame.position);
            func_182DB0(state->attached);
        }
        func_07A738(boss, &point, 0x21);
        DrawGlow(&point, D_001F77F4);
        func_07A738(boss, &point, 0x18);
        DrawGlow(&point, D_001F77F4);
    } else if (boss->phase == 1 && !(boss->flags & 0x20)) {
        Particle *particle;
        int joints;
        unsigned int i;

        index = -1;
        func_1850A8(boss, &index);
        state->slot = index;
        particle = func_185108(index);
        joints = func_07A520(boss);
        for (i = 0; i < 150; i++) {
            func_07A738(boss, &point, joints ? rand() % joints : 0);
            func_183220(particle, &point);
            particle++;
        }
        boss->flags |= 0x20;
        Subtract(&direction, &boss->position, GetPosition(&D_00220E40));
        Normalize(&direction);
        AddScaled(&config->prop->position, GetPosition(&D_00220E40), &direction, 4.0f);
        config->prop->position.y = 26.876f;
        config->prop->flags &= ~0x20;
        config->prop->flags &= ~0x10;
        func_13F108(config->prop, config->prop);
        config->prop->position.y += 1.0f;
    }
}
