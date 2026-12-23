/* RAC5 role
 * Symbol: func_113880
 * Name: UpdateRespawns
 * Kind: descriptive
 * Subsystem: Multiplayer / Respawn
 * Confidence: high
 * Behavior: Steps the respawn slots of the four players once per frame. A
 *   slot moves the player to its spawn point with the body hidden, waits four
 *   seconds, shows a prompt and waits for a button press, places the player at
 *   the camera view, starts the animation and the sound, and fades the body
 *   from bright to normal for one second. Slots of players without a number
 *   are reset.
 * Evidence: The accepted frame function LEVEL_16:0x1134D0 calls it with the
 *   frame time. func_114300 respawns a player and sets the respawned byte of
 *   the same slot array D_002DF608, func_114900 places the player at the spawn
 *   point, func_10F330 looks up the text of the prompt, and func_114758 resets
 *   a slot. The meaning of the values passed to func_038050 and func_0B93E0 is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x113880; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x113880 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    Matrix matrix;
    char pad40[0x24];
    int flags;
    unsigned int color;
    char pad6C[0xC];
    unsigned int layers;
} Actor;

typedef struct {
    Matrix matrix;
    char pad040[0x40];
    Matrix camera;
    char pad0C0[0x14];
    unsigned int pressed;
    char pad0D8[0x1C];
    int number;
    char pad0F8[0x4A4];
    Actor *actor;
    char pad5A0[4];
    Actor *shadow;
    char pad5A8[0x3B8];
    unsigned long state_bits;
    unsigned long action_bits;
    char pad970[0x38];
    int gadget;
    int last_gadget;
} Player;

typedef struct {
    Player *player;
    unsigned int state;
    float timer;
    int spawn;
    char pad10[0xD];
    unsigned char respawned;
    char pad1E[2];
} Slot;

typedef struct {
    Matrix matrix;
    char pad40[8];
} SpawnPoint;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct Voice Voice;

extern void *D_001A2130;
extern struct {
    Sound *value;
} D_001B831C;
extern const Matrix D_001CCC80;
extern Slot D_002DF608[4];
extern SpawnPoint D_002DF688[];

extern float sqrtf(float x);
extern const Matrix *func_000DD0(void);
extern void func_021578(Player *player, int state);
extern void func_037D78(Player *player);
extern void func_038050(Player *player, int value);
extern void func_06C090(void *manager, Player *player, char *animation);
extern void func_073518(Actor *actor, Sound *sound, Voice **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern int func_0A1F18(int row, int offset);
extern int func_0A2180(int row, const void *text, int offset, unsigned int duration);
extern void func_0A4320(int row, void *title, char *text, void *left, void *right);
extern void func_0B93E0(int value);
extern char *func_10F330(int key);
extern int func_112BD0(unsigned int key);
extern char *func_112D18(Actor *actor);
extern void func_114300(Player *player, Matrix *spawn);
extern void func_114758(Slot *slot);
extern void func_114900(Slot *slot, SpawnPoint *spawn);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void CopyMatrix(Matrix *out, const Matrix *in)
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

static __inline__ void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ void FollowCamera(Player *player)
{
    func_037D78(player);
    CopyMatrix(&player->camera, func_000DD0() ? func_000DD0() : &D_001CCC80);
}

static __inline__ void Hold(Player *player)
{
    func_038050(player, 0);
    func_0B93E0(5);
}

static __inline__ float Lerp(float a, float b, float t)
{
    return a * (1.0f - t) + b * t;
}

static __inline__ unsigned int Pack(float r, float g, float b, float a)
{
    return ((int)a << 24) | ((int)b << 16) | ((int)g << 8) | (int)r;
}

void func_113880(float step)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        Slot *slot = &D_002DF608[i];
        Player *player = slot->player;
        int gadget;

        slot->timer += step;
        if (player && player->number == 0) {
            func_114758(slot);
            continue;
        }
        switch (slot->state) {
        case 1:
            if (slot->respawned) {
                slot->state = 3;
                break;
            }
            slot->state = 2;
            slot->timer = 0.0f;
            func_114900(slot, &D_002DF688[slot->spawn]);
            FollowCamera(player);
            if (func_0A1F18(player->number - 1, -0x33) == 0)
                func_0A2180(player->number - 1, 0, -0x33, 0xFFFFFFFF);
            player->shadow->matrix.position.y += 10000.0f;
            player->shadow->flags |= 0x20;
            func_021578(player, 1);
            gadget = func_112BD0(2) ? 2 : 0;
            player->last_gadget = gadget;
            player->gadget = gadget;
            Hold(player);
            break;
        case 2:
            if (slot->respawned) {
                slot->state = 3;
                break;
            }
            FollowCamera(player);
            if (slot->timer > 4.0f)
                slot->state = 3;
            Hold(player);
            break;
        case 3:
            func_0A4320(player->number - 1, 0, func_10F330(0x239), 0, 0);
            FollowCamera(player);
            if (player->pressed & 0x4000) {
                Matrix spawn;

                CopyMatrix(&spawn, &player->camera);
                Copy4(&spawn.position, &player->matrix.position);
                func_114300(player, &spawn);
                player->actor->flags |= 0x40;
                player->actor->color = 0x1FFFFFF;
                player->state_bits |= 0x1000000000000000UL;
                player->action_bits &= ~4UL;
                slot->respawned = 1;
            }
            if (slot->respawned) {
                Sound *sound;

                func_06C090(D_001A2130, player, func_112D18(player->actor));
                player->actor->layers &= 0xFFF0FFFF;
                slot->state = 4;
                slot->timer = 0.0f;
                sound = D_001B831C.value;
                if (sound)
                    func_073518(player->actor, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
            }
            Hold(player);
            break;
        case 4:
            if ((player->action_bits & 4) || slot->timer >= 2.0f) {
                slot->timer = 0.0f;
                slot->state = 5;
            }
            Hold(player);
            break;
        case 5:
            player->actor->color = Pack(Lerp(255.0f, 255.0f, slot->timer), Lerp(255.0f, 255.0f, slot->timer), Lerp(255.0f, 255.0f, slot->timer), Lerp(1.0f, 255.0f, slot->timer));
            if (slot->timer >= 1.0f) {
                player->actor->flags &= ~0x40;
                player->actor->color = 0xFFFFFFFF;
                player->state_bits &= ~0x1000000000000000UL;
                slot->state = 6;
                slot->timer = 0.0f;
                Normalize(&player->matrix.right);
                Copy(&player->actor->matrix.right, &player->matrix.right);
                player->actor->layers = (player->actor->layers & 0xFFF0FFFF) | 0x20000;
            }
            Hold(player);
            break;
        case 6:
            func_114758(slot);
            break;
        }
    }
}
