/* RAC5 role
 * Symbol: func_112638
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
 *   frame time. func_1130B8 respawns a player and sets the respawned byte of
 *   the same slot array D_002DF988, func_1136B8 places the player at the spawn
 *   point, func_10DFE0 looks up the text of the prompt, and func_113510 resets
 *   a slot. The meaning of the values passed to func_0368E0 and func_0B83B8 is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x112638; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x112638 */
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

extern void *D_001A35B0;
extern struct {
    Sound *value;
} D_001B979C;
extern const Matrix D_001CE200;
extern Slot D_002DF988[4];
extern SpawnPoint D_002DFA08[];

extern float sqrtf(float x);
extern const Matrix *func_000E40(void);
extern void func_020BC0(Player *player, int state);
extern void func_036608(Player *player);
extern void func_0368E0(Player *player, int value);
extern void func_06B7C8(void *manager, Player *player, char *animation);
extern void func_072BC8(Actor *actor, Sound *sound, Voice **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern int func_0A0F10(int row, int offset);
extern int func_0A1178(int row, const void *text, int offset, unsigned int duration);
extern void func_0A3318(int row, void *title, char *text, void *left, void *right);
extern void func_0B83B8(int value);
extern char *func_10DFE0(int key);
extern int func_111988(unsigned int key);
extern char *func_111AD0(Actor *actor);
extern void func_1130B8(Player *player, Matrix *spawn);
extern void func_113510(Slot *slot);
extern void func_1136B8(Slot *slot, SpawnPoint *spawn);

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
    func_036608(player);
    CopyMatrix(&player->camera, func_000E40() ? func_000E40() : &D_001CE200);
}

static __inline__ void Hold(Player *player)
{
    func_0368E0(player, 0);
    func_0B83B8(5);
}

static __inline__ float Lerp(float a, float b, float t)
{
    return a * (1.0f - t) + b * t;
}

static __inline__ unsigned int Pack(float r, float g, float b, float a)
{
    return ((int)a << 24) | ((int)b << 16) | ((int)g << 8) | (int)r;
}

void func_112638(float step)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        Slot *slot = &D_002DF988[i];
        Player *player = slot->player;
        int gadget;

        slot->timer += step;
        if (player && player->number == 0) {
            func_113510(slot);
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
            func_1136B8(slot, &D_002DFA08[slot->spawn]);
            FollowCamera(player);
            if (func_0A0F10(player->number - 1, -0x33) == 0)
                func_0A1178(player->number - 1, 0, -0x33, 0xFFFFFFFF);
            player->shadow->matrix.position.y += 10000.0f;
            player->shadow->flags |= 0x20;
            func_020BC0(player, 1);
            gadget = func_111988(2) ? 2 : 0;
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
            func_0A3318(player->number - 1, 0, func_10DFE0(0x239), 0, 0);
            FollowCamera(player);
            if (player->pressed & 0x4000) {
                Matrix spawn;

                CopyMatrix(&spawn, &player->camera);
                Copy4(&spawn.position, &player->matrix.position);
                func_1130B8(player, &spawn);
                player->actor->flags |= 0x40;
                player->actor->color = 0x1FFFFFF;
                player->state_bits |= 0x1000000000000000UL;
                player->action_bits &= ~4UL;
                slot->respawned = 1;
            }
            if (slot->respawned) {
                Sound *sound;

                func_06B7C8(D_001A35B0, player, func_111AD0(player->actor));
                player->actor->layers &= 0xFFF0FFFF;
                slot->state = 4;
                slot->timer = 0.0f;
                sound = D_001B979C.value;
                if (sound)
                    func_072BC8(player->actor, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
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
            func_113510(slot);
            break;
        }
    }
}
