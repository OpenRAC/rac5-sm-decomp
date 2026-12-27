/* RAC5 role
 * Symbol: func_034478
 * Name: ResetPlayerState
 * Kind: inferred
 * Subsystem: Player / Multiplayer
 * Confidence: high
 * Behavior: Puts a player record back to its starting state. It copies the
 *   identity transform, sets up the springs that follow heading, tilt, scale
 *   and lean, clears the action, timers and velocity, and sets or clears the
 *   player flags. It picks two random delays, runs the reset calls of the
 *   player parts, drops an active effect, clears one flag of the body and
 *   writes the settings of the two foot trackers.
 * Evidence: func_013088 and func_013068 are the setup calls of a vector
 *   spring and a plain spring, and func_0266C8 the setup of a tracker block,
 *   called for +0x5EC and +0x7A8. The placements of func_05DA80 and
 *   func_020A48 reset parts of the same player record. g_bRenderPlayerShadow
 *   is a named import that is cleared. The meaning of the single flag bits is
 *   not established.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x034568
 *   share this behavior
 */

/* LEVEL_16.REL:0x034568 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u64;

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct { float m[9]; } Matrix3;

typedef struct {
    float value;
    float target;
    int state;
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct {
    Vec4 value;
    Vec4 target;
    Vec4 velocity;
    float stiffness;
    float damping;
    float limit;
} VectorSpring;

typedef struct {
    char pad00[0x64];
    int flags;
} Mesh;

typedef struct Effect Effect;

typedef struct {
    int moves[4];
    Vec3 directions[3];
    float width;
    float offset;
    float height;
    float low;
    float turn;
    float tilt;
    Vec3 side;
} Settings;

typedef struct {
    u64 low : 32;
    u64 bit32 : 1;
    u64 bit33 : 1;
    u64 bit34 : 1;
    u64 bit35 : 1;
    u64 bit36 : 1;
    u64 bit37 : 1;
    u64 bit38 : 1;
    u64 bit39 : 1;
    u64 bit40 : 1;
    u64 bit41 : 1;
    u64 bit42 : 1;
    u64 bit43 : 1;
    u64 bit44 : 1;
    u64 bit45 : 1;
    u64 bit46 : 1;
    u64 bit47 : 1;
    u64 bit48 : 1;
    u64 bit49 : 1;
    u64 bit50 : 1;
    u64 bit51 : 1;
    u64 bit52 : 1;
    u64 bit53 : 1;
    u64 bit54 : 1;
    u64 bit55 : 1;
    u64 bit56 : 1;
    u64 bit57 : 1;
    u64 bit58 : 1;
    u64 bit59 : 1;
    u64 bit60 : 1;
    u64 bit61 : 1;
    u64 bit62 : 1;
    u64 bit63 : 1;
} Flags;

typedef struct {
    Matrix matrix;
    char pad040[0x100 - 0x40];
    short action;
    short next_action;
    short action_time;
    char pad106[0x110 - 0x106];
    float f110;
    float f114;
    float f118;
    float f11C;
    float f120;
    float f124;
    char pad128[0x134 - 0x128];
    float f134;
    float f138;
    char pad13C[0x144 - 0x13C];
    float f144;
    char pad148[0x154 - 0x148];
    float f154;
    char pad158[0x160 - 0x158];
    int i160;
    int i164;
    int i168;
    char pad16C[0x1B4 - 0x16C];
    Vec4 rotation;
    VectorSpring heading;
    VectorSpring facing;
    Spring blend;
    Spring scale;
    float f26C;
    float f270;
    float f274;
    Vec4 start;
    char pad288[0x2A8 - 0x288];
    Vec3 direction;
    char pad2B4[0x2C0 - 0x2B4];
    float turn_speed;
    char pad2C4[0x2DC - 0x2C4];
    Spring lean;
    VectorSpring tilt;
    char pad330[1];
    u8 b331;
    char pad332[0x368 - 0x332];
    float f368;
    int i36C;
    char pad370[0x538 - 0x370];
    u8 b538;
    char pad539[0x574 - 0x539];
    int i574;
    char pad578[0x59C - 0x578];
    Mesh *body;
    char pad5A0[0x5D4 - 0x5A0];
    Effect *effect;
    char pad5D8[0x5EC - 0x5D8];
    char left[0x7A8 - 0x5EC];
    char right[0x960 - 0x7A8];
    Flags flags;
    u64 more_flags;
    char pad970[0x984 - 0x970];
    int i984;
    char pad988[0x994 - 0x988];
    float f994;
    char pad998[0xA84 - 0x998];
    float blink_delay;
    int blink_kind;
    float blink_limit;
    float look_delay;
    int look_kind;
    float fA98;
    float fA9C;
    float fAA0;
    Vec3 velocity;
    char padAB0[4];
    Matrix3 orientation;
    char padAD8[4];
    Matrix previous;
    char padB1C[0xB28 - 0xB1C];
    float fB28;
    float fB2C;
    char padB30[0xD94 - 0xB30];
    float fD94;
    char padD98[0xDA4 - 0xD98];
    int iDA4;
    char padDA8[0xDB4 - 0xDA8];
    int iDB4;
    char padDB8[0xDD4 - 0xDB8];
    int iDD4;
    char padDD8[0xF10 - 0xDD8];
    u64 weapon_flags;
    char padF18[0xFB0 - 0xF18];
    float fFB0;
    char padFB4[0xFC0 - 0xFB4];
    float fFC0;
    float fFC4;
    char padFC8[4];
    u8 bFCC;
    char padFCD[0xFEC - 0xFCD];
    int iFEC;
} Player;

extern Matrix D_001CCC80;
extern Matrix3 D_001CCCC0;
extern Vec4 D_001CCD38;
extern Vec4 D_001CCD48;
extern u8 g_bRenderPlayerShadow;

extern int rand(void);
extern void func_013068(Spring *, float, float, float, float);
extern void func_013088(VectorSpring *, Vec4 *, float, float, float);
extern void func_05DA80(Player *);
extern void func_04A5D8(Player *);
extern void func_04B530(Player *);
extern void func_05B740(Player *);
extern void func_050768(Player *);
extern void func_054898(void);
extern void func_0559D0(Player *);
extern void func_112418(Player *);
extern void func_020A48(Player *);
extern void func_06F940(Effect *, int);
extern void func_104878(Vec3 *, float, float, float);
extern void func_0266C8(void *, Settings *);

static inline void Copy(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static inline void Copy3(Vec3 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Clear(Vec3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void CopyMatrix(Matrix *out, const Matrix *m)
{
    out->forward.x = m->forward.x;
    out->forward.y = m->forward.y;
    out->forward.z = m->forward.z;
    out->forward.w = m->forward.w;
    out->right.x = m->right.x;
    out->right.y = m->right.y;
    out->right.z = m->right.z;
    out->right.w = m->right.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->position.x = m->position.x;
    out->position.y = m->position.y;
    out->position.z = m->position.z;
    out->position.w = m->position.w;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

void func_034478(Player *player)
{
    Settings settings;

    CopyMatrix(&player->matrix, &D_001CCC80);
    Copy(&player->start, &player->matrix.position);
    Copy(&player->rotation, &D_001CCD38);
    player->f26C = 0.0f;
    player->turn_speed = 12.500249f;
    func_013088(&player->facing, &player->matrix.forward, 0.3f, 0.2f, 10000.0f);
    func_013068(&player->blend, 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013068(&player->scale, 1.0f, 0.1f, 0.2f, 100000.0f);
    player->f270 = 0.0f;
    player->f274 = 0.0f;
    func_013088(&player->heading, &player->matrix.forward, 0.3f, 0.2f, 10000.0f);
    Copy3(&player->direction, &player->matrix.forward);
    player->orientation = D_001CCCC0;
    Clear(&player->velocity);
    player->i168 = 0;
    player->f138 = 0.0f;
    player->f134 = 0.0f;
    player->f144 = 0.0f;
    player->f154 = 0.0f;
    player->i160 = 0;
    player->i164 = 0;
    player->fB28 = 0.0f;
    player->f120 = -0.06912f;
    player->f124 = -0.01152f;
    player->f110 = 0.408f;
    player->f114 = (0.16f * STEP);
    player->f118 = (0.6f * STEP);
    player->f11C = 0.072f;
    player->fB2C = 100.0f;
    func_013068(&player->lean, 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013088(&player->tilt, &D_001CCD48, 0.1f, 0.2f, 100000.0f);
    player->b331 = 0;
    player->action = 0;
    player->action_time = 0;
    player->i36C = 0;
    player->b538 = 0;
    player->next_action = -1;
    func_05DA80(player);
    player->flags.bit33 = 0;
    player->flags.bit34 = 1;
    player->flags.bit35 = 1;
    player->flags.bit32 = 1;
    player->flags.bit36 = 0;
    player->flags.bit37 = 0;
    player->flags.bit38 = 0;
    player->flags.bit39 = 0;
    player->flags.bit42 = 1;
    player->flags.bit43 = 0;
    player->flags.bit44 = 0;
    player->flags.bit45 = 0;
    player->flags.bit47 = 1;
    player->flags.bit46 = 0;
    player->flags.bit49 = 0;
    player->flags.bit50 = 0;
    player->flags.bit52 = 0;
    player->flags.bit56 = 0;
    player->flags.bit57 = 0;
    player->flags.bit58 = 0;
    player->flags.bit59 = 0;
    player->flags.bit60 = 0;
    player->flags.bit61 = 0;
    player->flags.bit62 = 0;
    player->flags.bit63 = 1;
    player->more_flags &= ~0x20UL;
    player->more_flags |= 0x80;
    player->more_flags |= 0x100;
    player->weapon_flags &= ~0x20UL;
    player->f368 = 0.6f;
    player->i984 = 0;
    player->blink_delay = RandomRange(5.0000997f, 12.000239372253418f);
    player->look_delay = RandomRange(5.0000997f, 12.000239372253418f);
    player->look_kind = 0x4A;
    player->blink_kind = 2;
    player->blink_limit = 12.000239372253418f;
    player->fFB0 = 0.8f;
    player->fA98 = 0.0f;
    player->fA9C = 0.0f;
    player->fAA0 = 0.0f;
    player->iDA4 = 0;
    player->iDB4 = 0;
    player->fD94 = 0.0f;
    player->f994 = 0.0f;
    player->previous = D_001CCC80;
    player->iFEC = 0;
    func_04A5D8(player);
    func_04B530(player);
    func_05B740(player);
    func_050768(player);
    func_054898();
    func_0559D0(player);
    func_112418(player);
    func_020A48(player);
    if (player->effect) {
        func_06F940(player->effect, 1);
        player->effect = 0;
    }
    if (player->body)
        player->body->flags &= ~8;
    settings.turn = -50.0f;
    settings.tilt = -10.0f;
    settings.moves[0] = 0x67;
    settings.moves[1] = 0x63;
    settings.moves[2] = 0x64;
    settings.moves[3] = 0x65;
    settings.width = 2.0f;
    settings.offset = 0.0f;
    settings.height = 0.75f;
    settings.low = -0.3f;
    func_104878(&settings.directions[0], 0.0f, -1.0f, 0.0f);
    func_104878(&settings.directions[1], 0.0f, -1.0f, 0.0f);
    func_104878(&settings.directions[2], 0.0f, -1.0f, 0.0f);
    func_104878(&settings.side, 1.0f, 0.0f, 0.0f);
    func_0266C8(player->left, &settings);
    settings.turn = -50.0f;
    settings.tilt = -10.0f;
    settings.moves[0] = 0x60;
    settings.moves[1] = 0x5C;
    settings.moves[2] = 0x5D;
    settings.moves[3] = 0x5E;
    settings.width = 2.0f;
    settings.offset = 0.0f;
    settings.height = 0.75f;
    settings.low = -0.3f;
    func_104878(&settings.directions[0], 0.0f, -1.0f, 0.0f);
    func_104878(&settings.directions[1], 0.0f, -1.0f, 0.0f);
    func_104878(&settings.directions[2], 0.0f, -1.0f, 0.0f);
    func_104878(&settings.side, 1.0f, 0.0f, 0.0f);
    func_0266C8(player->right, &settings);
    player->fFC0 = 0.0f;
    player->fFC4 = 0.0f;
    player->bFCC = 0;
    player->i574 = 0;
    player->iDD4 = 0;
    g_bRenderPlayerShadow = 0;
}
