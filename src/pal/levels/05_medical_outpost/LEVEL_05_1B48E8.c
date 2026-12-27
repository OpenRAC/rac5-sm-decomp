/* RAC5 role
 * Symbol: func_1B48E8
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
 *   (LEVEL_01:0x142F50). func_099660 draws each glow with a color from
 *   D_00215760, func_07A140 tests the player animation, and func_0D54F8 with
 *   func_0D5000 run the prompt from the texts of keys 0x1901 and 0x164B. The
 *   meaning of the player mode 0x43 is not named.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x1B5D90
 */

/* LEVEL_05.REL:0x1B5D90 */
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
extern Pickup *D_001F7EFC;
extern Vec4 D_00215748;
extern int D_00215760[2];
extern Player D_00220E40;
extern Sprites D_00283C80;
extern char D_0038FAC0[];

extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern void func_0010F0(int index, char *update, char *camera);
extern void func_00D6C8(char *camera, Vec4 *target, float yaw, float pitch, float height, float distance, float lift);
extern void func_022CE0(Player *player, int mode);
extern int func_036748(Player *player);
extern void func_0399D8(int value);
extern void func_049B38(Player *player, Matrix *matrix);
extern void func_052768(Player *player);
extern void func_0686A8(Player *player, int flag);
extern int func_0687E8(Player *player);
extern void func_079CF8(Pickup *pickup, int notify);
extern int func_07A140(PlayerMoby *moby, int mode);
extern void func_07A1C8(PlayerMoby *moby, float time, unsigned int animation);
extern void func_07A398(PlayerMoby *moby, unsigned int animation, float blend, int a, int b, float rate);
extern void func_07ABF0(float value);
extern void func_085740(unsigned int mode);
extern void func_099660(Vec4 *position, unsigned int flags, float width, float height, int color, float cosine, float sine, int depth);
extern unsigned int func_0D5000(void);
extern void func_0D54F8(int mode, const char *text, const char *first, const char *second);
extern void func_11FD88(Rotation *out, float angle);
extern void func_120C88(Matrix *out, Matrix *a, Rotation *b);
extern void func_121920(Vec3 *out, Matrix *matrix, Vec4 *in);
extern char *func_12DE28(int key);
extern void func_1B4DF8(Pickup *pickup);
extern void func_1B4F60(void *moby);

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
    func_099660(point, flags, size, size, color, cosine, sine, -100);
}

static __inline__ void StepGlow(Glow *glow)
{
    glow->angle = WrapAngle(glow->angle + glow->spin);
    glow->phase = WrapAngle(glow->phase + glow->phaseStep);
}

void func_1B48E8(Pickup *pickup)
{
    PickupConfig *config = pickup->config;
    PickupState *data = pickup->data;
    Player *player = &D_00220E40;

    switch (pickup->state) {
    case 0: {
        Rotation rotation;
        Vec4 point;
        unsigned int i;
        Glow *glow;
        unsigned int flags;
        int color;
        float size;

        func_11FD88(&rotation, (0.10471976548433304f * STEP));
        func_120C88(&pickup->matrix, &pickup->matrix, &rotation);
        AddScaled(&point, &pickup->matrix.position, &pickup->matrix.right, 0.6f);
        for (i = 0; i < 2; i++) {
            StepGlow(&data->glows[i]);
            glow = &data->glows[i];

            flags = (D_00283C80.texture << 16) | 0x80007045;
            color = D_00215760[i];
            size = glow->size + glow->amplitude * sinf(glow->phase);
            DrawGlow(&point, flags, color, size, glow->angle);
        }
        if (DistanceSquared(&pickup->matrix.position, &player->position) <= 2.25f) {
            Vec3 position;

            if ((unsigned char)func_036748(&D_00220E40) || config->taken) {
                func_1B4DF8(pickup);
                return;
            }
            if (func_0687E8(player))
                func_0686A8(player, 1);
            pickup->state = 1;
            player->mode = 0x43;
            player->nextMode = 0x43;
            func_022CE0(player, 0);
            data->update = player->moby->hooks->update;
            player->moby->hooks->update = func_1B4F60;
            D_001F7EFC = pickup;
            func_07ABF0(0.0f);
            func_121920(&position, &data->matrix, &D_00215748);
            Set3(&pickup->matrix.position, position.x, position.y, position.z);
            if (config->special) {
                func_07A398(player->moby, 0x50, 0.125f, 0, 1, 0.0f);
                func_052768(player);
            } else {
                func_00D6C8(D_0038FAC0, &pickup->matrix.position, config->yaw, config->pitch, config->height, config->distance, config->lift);
                func_0010F0(0, D_00001370, D_0038FAC0);
                func_049B38(&D_00220E40, &data->matrix);
                func_07A1C8(D_00220E40.moby, 0.0f, 0x50);
                func_0399D8(1);
            }
        }
        break;
    }
    case 1:
        if (func_07A140(player->moby, 0))
            func_1B4DF8(pickup);
        else if (config->special)
            func_052768(player);
        else
            func_0399D8(1);
        break;
    case 2: {
        const char *text;

        func_085740(0x400);
        text = func_12DE28(0x1901);
        func_0D54F8(1, text, func_12DE28(0x164B), 0);
        if (func_0D5000() == 1) {
            func_085740(2);
            func_079CF8(pickup, 1);
        }
        break;
    }
    }
}
