/* USA LEVEL_01.REL 0x1434C8, retained for matching review.
 * The pinned profile links all 336 bytes at the representative placement.
 * Resolve the local call and data roles independently at the other eight placements.
 */
typedef struct {
    char reserved[0x20];
    unsigned char special;
} ActorConfig;

typedef struct {
    char reserved[0x84];
    unsigned int effect;
} ActorState;

typedef struct {
    char reserved[0xDC];
    unsigned int effect;
} EffectState;

typedef struct {
    char reserved[0x48];
    EffectState *effect;
} PlayerObject;

typedef struct {
    char reserved[0x100];
    short kind;
    char reserved_102[0x59C - 0x102];
    PlayerObject *object;
} Player;

typedef struct {
    char reserved[0x46];
    unsigned char profile;
    char reserved_47[0x54 - 0x47];
    ActorConfig *config;
    ActorState *state;
} Actor;

extern Player D_00235140;
extern char D_00391958[];
extern int D_0021A7F0;
extern int D_002071B4;

extern int func_038A38(char *player);
extern int func_000378(int profile, int value, unsigned char enabled);
extern int func_0001A8(int profile);
extern int func_000200(int profile);
extern char *func_1324B0(int key);
extern char *strncpy(char *destination, const char *source, unsigned int size);
extern int func_0A8D40(char *destination, int key, char *first, char *second, char *third);
extern void func_0B9058(char *text, int flag, int duration);
extern int func_1332A0(int slot);
extern void func_07D550(float value);
extern void func_07C670(Actor *actor, int mode);
extern void func_001138(int index);
extern void func_023D48(Player *player, int mode);

void func_1434C8(Actor *actor)
{
    char name[64];
    ActorConfig *config = actor->config;
    int special = func_038A38((char *)&D_00235140);
    int key;
    char *title;
    char *message;

    func_000378(actor->profile, 1, (unsigned char)(special ^ 1));
    key = func_0001A8(actor->profile);
    strncpy(name, func_1324B0(key), sizeof(name));
    message = D_00391958;
    key = func_000200(actor->profile);
    title = func_1324B0(key);
    func_0A8D40(message, 0x22A, name, title, 0);
    func_0B9058(message, 0, 0x5A);
    func_1332A0(D_0021A7F0);
    func_07D550(1.0f);
    D_002071B4 = 0;
    func_07C670(actor, 1);
    if (!special) {
        if (!config->special) {
            func_001138(0);
        }
        D_00235140.kind = actor->config->special ? 0x1F : 0;
        func_023D48(&D_00235140, 1);
        {
            unsigned int effect = actor->state->effect;
            PlayerObject *object = D_00235140.object;

            object->effect->effect = effect;
        }
    }
}
