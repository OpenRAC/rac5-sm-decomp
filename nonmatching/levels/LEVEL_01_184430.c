/* USA LEVEL_01.REL:0x184430, 836-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0. Linked 804 bytes,
 * 192 differing words, first at +0x8. No matching credit.
 * 836-byte LaserTracer update.
 * The prologue and the two angle-smoothing blocks still differ.
 * Reopen with the state layout and the call contracts of 182F90 and 181BE8 reviewed across placements.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef void (*HookCallback)(char *);

typedef struct Hook {
    char pad_00[0xE0];
    HookCallback callback;
} Hook;

typedef struct Mid {
    char pad_00[0x48];
    Hook *hook;
} Mid;

typedef struct Owner {
    char pad_00[0xF8];
    int player_id;
    char pad_FC[0x1B8];
    Vec3 position;
    char pad_2C0[0x2DC];
    Mid *mid;
    char pad_5A0[0x3C0];
    unsigned long long flags;
} Owner;

typedef struct Node {
    Owner *owner;
    char pad_04[4];
    float timer;
    unsigned char pending;
    unsigned char flag_update;
    char pad_0E[2];
    Vec3 position;
    unsigned char aim_enabled;
    char pad_1D[3];
    Vec3 direction;
    float horizontal;
    float horizontal_speed;
    float horizontal_target;
    float vertical;
    float vertical_speed;
    float vertical_target;
    char tail[1];
} Node;

typedef struct Actor {
    char pad_00[0x46];
    unsigned char active;
    char pad_47[0x11];
    Node *node;
} Actor;

extern char D_00395FE0[];
extern char D_00396B10[];

extern void func_1843A8(unsigned char *actor, unsigned char *owner);
extern int func_024628(int slot, int player);
struct Dst18;
struct Src18;
struct This17D5D0;

extern void func_1D3C50(struct Dst18 *destination, struct Src18 *source);
extern void func_06AE40(char *owner, int callback);
extern int func_06AB80(char *owner);
extern void func_182F90(Actor *actor, char *entry);
extern void func_180580(char *actor, char *state, char *entry);
extern void func_181BE8(Node *node, char *entry);
extern void func_17D5D0(struct This17D5D0 *actor);
extern void func_1840C8(char *owner);
extern void func_1825B0(char *owner);
extern void func_03C810(char *owner);
extern float cosf(float angle);
extern float sqrtf(float value);

void func_184430(Actor *actor)
{
    Node *node = actor->node;
    Owner *owner = node->owner;
    Node *current;
    int upgrade;
    char *entry;

    if (node->flag_update != 0) {
        owner->flags = (owner->flags & ~(1ULL << 49)) |
                       ((unsigned long long)(node->flag_update & 1u) << 49);
        owner->position = node->position;
        node->flag_update = 0;
    }

    func_1843A8((unsigned char *)actor, (unsigned char *)owner);
    upgrade = *(int *)(func_024628(11, owner->player_id) + 0x3C);
    if (upgrade > 2)
        upgrade = 3;
    entry = D_00395FE0 + upgrade * 0x250;
    func_1D3C50((struct Dst18 *)D_00396B10, (struct Src18 *)(entry + 0x124));
    func_06AE40((char *)owner, (int)func_1840C8);
    node->timer -= 1.0f;
    if (actor->active != 0)
        func_06AB80((char *)owner);
    node->pending = 0;
    func_182F90(actor, entry);

    if (actor->active != 0 && func_06AB80((char *)owner) == 0) {
        current = actor->node;
        current->owner->mid->hook->callback = func_1825B0;
    } else {
        current = actor->node;
        current->vertical_target = 0.0f;
        current->aim_enabled = 0;
        current->horizontal_target = 0.0f;
        current->owner->mid->hook->callback = func_03C810;
    }
    func_180580((char *)actor, node->tail, entry);
    func_181BE8(node, entry);

    if (node->aim_enabled != 0) {
        const float gain = 0.6666667f;
        const float damping = 0.5134171f;
        float dx = node->horizontal - node->horizontal_target;
        float dy = node->vertical - node->vertical_target;
        float sx = (node->horizontal_speed + dx * gain) * damping;
        float sy = (node->vertical_speed + dy * gain) * damping;
        float stepx = sx + dx * damping;
        float stepy = sy + dy * damping;
        float horizontal = stepx + node->horizontal_target;
        float vertical = stepy + node->vertical_target;
        float cos_horizontal;
        float sin_horizontal;
        float cos_vertical;
        float sin_vertical;

        node->horizontal = horizontal;
        node->vertical = vertical;
        node->vertical_speed = sy - stepy * gain;
        node->horizontal_speed = sx - stepx * gain;

        cos_horizontal = cosf(horizontal);
        sin_horizontal = sqrtf(1.0f - cos_horizontal * cos_horizontal);
        if (horizontal < 0.0f)
            sin_horizontal = -sin_horizontal;
        cos_vertical = cosf(vertical);
        sin_vertical = sqrtf(1.0f - cos_vertical * cos_vertical);
        if (vertical < 0.0f)
            sin_vertical = -sin_vertical;

        node->direction.x = cos_vertical * sin_horizontal;
        node->direction.z = cos_vertical * cos_horizontal;
        node->direction.y = -sin_vertical;
        func_17D5D0((struct This17D5D0 *)actor);
    }
}
