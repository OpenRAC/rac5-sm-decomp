/* RAC5 role
 * Symbol: func_1D04E8
 * Name: UpdateTitaniumBolt
 * Kind: descriptive
 * Subsystem: Pickups / Titanium bolt
 * Confidence: high
 * Behavior: Update callback of the titanium bolt pickup. While it waits, it
 *   turns the object, steps and draws two rotating glows, and when the player
 *   stands within one and a half units it either releases the bolt or starts
 *   the pick-up scene: the player enters mode 0x43, its skeleton callback is
 *   replaced and restored later, and the camera or a prompt animation is
 *   started. The second state waits for that animation, the third shows a
 *   prompt and frees the object when it is confirmed.
 * Evidence: The function is the update slot of the TitaniumBolt class and
 *   shares its scene code with the update callback of ArmorPickup
 *   (LEVEL_01:0x142F50). func_09DFE0 draws each glow with a color from
 *   D_0023F130, func_07EC38 tests the player animation, and func_0D8FB0 with
 *   func_0D8AB8 run the prompt from the texts of keys 0x1901 and 0x164B. The
 *   meaning of the player mode 0x43 is not named.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1D19F8
 */

/* LEVEL_07.REL:0x1D19F8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float m[12];
} Rotation;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Pickup Pickup;

typedef struct {
    float height;
    float distance;
    float lift;
    float pitch;
    float yaw;
    unsigned char special;
    unsigned char taken;
} PickupConfig;

typedef struct {
    float angle;
    float spin;
    float phase;
    float phaseStep;
    float size;
    float amplitude;
    float pad18;
} Glow;

typedef struct {
    Matrix matrix;
    Glow glows[2];
    char pad78[0x1C];
    void (*update)(void *moby);
} PickupState;

struct Pickup {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    char pad46[0x0E];
    PickupConfig *config;
    PickupState *data;
};

typedef struct {
    char pad00[0xDC];
    void (*update)(void *moby);
} Hooks;

typedef struct {
    char pad00[0x48];
    Hooks *hooks;
} PlayerMoby;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0xC4];
    short mode;
    short nextMode;
    char pad104[0x498];
    PlayerMoby *moby;
} Player;

typedef struct {
    char pad00[0xB0];
    int texture;
} Sprites;

extern char D_00001370[];
extern Pickup *D_0021DB24;
extern Vec4 D_0023F118;
extern int D_0023F130[2];
extern Player D_0024AA40;
extern Sprites D_002AD6C0;
extern char D_003AE110[];

extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern void func_0010F0(int index, char *update, char *camera);
extern void func_00D6C8(char *camera, Vec4 *target, float yaw, float pitch, float height, float distance, float lift);
extern void func_0241A8(Player *player, int mode);
extern int func_038F68(Player *player);
extern void func_03C388(int value);
extern void func_04C4D8(Player *player, Matrix *matrix);
extern void func_055370(Player *player);
extern void func_06B748(Player *player, int flag);
extern int func_06B888(Player *player);
extern void func_07E7F0(Pickup *pickup, int notify);
extern int func_07EC38(PlayerMoby *moby, int mode);
extern void func_07ECC0(PlayerMoby *moby, float time, unsigned int animation);
extern void func_07EE90(PlayerMoby *moby, unsigned int animation, float blend, int a, int b, float rate);
extern void func_07F6B8(float value);
extern void func_089EB8(unsigned int mode);
extern void func_09DFE0(Vec4 *position, unsigned int flags, float width, float height, int color, float cosine, float sine, int depth);
extern unsigned int func_0D8AB8(void);
extern void func_0D8FB0(int mode, const char *text, const char *first, const char *second);
extern void func_127440(Rotation *out, float angle);
extern void func_1281E8(Matrix *out, Matrix *a, Rotation *b);
extern void func_128E80(Vec3 *out, Matrix *matrix, Vec4 *in);
extern char *func_1354B0(int key);
extern void func_1D09F8(Pickup *pickup);
extern void func_1D0B60(void *moby);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set3(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(Vec4 *out, Vec4 *a, Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float DistanceSquared(Vec4 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927410125732f)
        angle -= 6.2831854820251465f;
    else if (angle < -3.1415927410125732f)
        angle += 6.2831854820251465f;
    return angle;
}

static __inline__ void DrawGlow(Vec4 *point, unsigned int flags, int color, float size, float angle)
{
    float cosine = cosf(angle);
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    func_09DFE0(point, flags, size, size, color, cosine, sine, -100);
}

static __inline__ void StepGlow(Glow *glow)
{
    glow->angle = WrapAngle(glow->angle + glow->spin);
    glow->phase = WrapAngle(glow->phase + glow->phaseStep);
}

void func_1D04E8(Pickup *pickup)
{
    PickupConfig *config = pickup->config;
    PickupState *data = pickup->data;
    Player *player = &D_0024AA40;

    switch (pickup->state) {
    case 0: {
        Rotation rotation;
        Vec4 point;
        unsigned int i;
        Glow *glow;
        unsigned int flags;
        int color;
        float size;

        func_127440(&rotation, (0.10471976548433304f * STEP));
        func_1281E8(&pickup->matrix, &pickup->matrix, &rotation);
        AddScaled(&point, &pickup->matrix.position, &pickup->matrix.right, 0.6f);
        for (i = 0; i < 2; i++) {
            StepGlow(&data->glows[i]);
            glow = &data->glows[i];

            flags = (D_002AD6C0.texture << 16) | 0x80007045;
            color = D_0023F130[i];
            size = glow->size + glow->amplitude * sinf(glow->phase);
            DrawGlow(&point, flags, color, size, glow->angle);
        }
        if (DistanceSquared(&pickup->matrix.position, &player->position) <= 2.25f) {
            Vec3 position;

            if ((unsigned char)func_038F68(&D_0024AA40) || config->taken) {
                func_1D09F8(pickup);
                return;
            }
            if (func_06B888(player))
                func_06B748(player, 1);
            pickup->state = 1;
            player->mode = 0x43;
            player->nextMode = 0x43;
            func_0241A8(player, 0);
            data->update = player->moby->hooks->update;
            player->moby->hooks->update = func_1D0B60;
            D_0021DB24 = pickup;
            func_07F6B8(0.0f);
            func_128E80(&position, &data->matrix, &D_0023F118);
            Set3(&pickup->matrix.position, position.x, position.y, position.z);
            if (config->special) {
                func_07EE90(player->moby, 0x50, 0.125f, 0, 1, 0.0f);
                func_055370(player);
            } else {
                func_00D6C8(D_003AE110, &pickup->matrix.position, config->yaw, config->pitch, config->height, config->distance, config->lift);
                func_0010F0(0, D_00001370, D_003AE110);
                func_04C4D8(&D_0024AA40, &data->matrix);
                func_07ECC0(D_0024AA40.moby, 0.0f, 0x50);
                func_03C388(1);
            }
        }
        break;
    }
    case 1:
        if (func_07EC38(player->moby, 0))
            func_1D09F8(pickup);
        else if (config->special)
            func_055370(player);
        else
            func_03C388(1);
        break;
    case 2: {
        const char *text;

        func_089EB8(0x400);
        text = func_1354B0(0x1901);
        func_0D8FB0(1, text, func_1354B0(0x164B), 0);
        if (func_0D8AB8() == 1) {
            func_089EB8(2);
            func_07E7F0(pickup, 1);
        }
        break;
    }
    }
}
