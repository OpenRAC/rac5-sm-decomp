/* RAC5 role
 * Symbol: func_1434C8
 * Name: CompleteArmorPickup
 * Kind: descriptive
 * Subsystem: Pickups / ArmorPickup
 * Confidence: high
 * Behavior: Completes the armor pickup. It unlocks the armor piece of the
 *   pickup, builds the message 0x22A from the two names of the piece and shows
 *   it for 90 frames, starts a save, clears D_002071B4 and removes the pickup.
 *   Unless the player was in one of two special modes, it then ends the
 *   pick-up scene: the mode of the player becomes 31 or 0 by a flag of the
 *   configuration, the player is enabled again and its saved update hook is
 *   restored.
 * Evidence: The update callback of the class ArmorPickup calls it when the
 *   pick-up animation has ended. func_1324B0 returns a name string,
 *   func_0A8D40 formats a message, func_1332A0 starts a save operation, and
 *   the stored word at 0x84 is the hook that the update callback replaced. The
 *   meaning of the configuration flag is inferred.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1434C8; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1434C8 */
typedef struct {
    char pad00[0x20];
    unsigned char hidden_base;
} Config;

typedef struct {
    char pad00[0x84];
    int saved_hook;
} PickupState;

typedef struct {
    char pad00[0xDC];
    int hook;
} PlayerModel;

typedef struct {
    char pad00[0x48];
    PlayerModel *model;
} PlayerObject;

typedef struct {
    char pad00[0x100];
    short mode;
    char pad102[0x49A];
    PlayerObject *object;
} Player;

typedef struct {
    char pad00[0x46];
    unsigned char slot;
    char pad47[0xD];
    Config *config;
    PickupState *state;
} Pickup;

extern Player D_00235140;
extern char D_00391958[];
extern int D_0021A7F0;
extern int D_002071B4;

extern char *strncpy(char *dst, const char *src, unsigned int size);

extern int func_038A38(char *object);
extern int func_000378(int slot, int value, int flag);
extern int func_0001A8(int slot);
extern int func_000200(int slot);
extern char *func_1324B0(int key);
extern int func_0A8D40(char *dst, int message, char *first, char *second, char *third);
extern void func_0B9058(char *text, int flag, int frames);
extern int func_1332A0(int slot);
extern void func_07D550(float value);
extern void func_07C670(Pickup *pickup, int notify);
extern void func_001138(int index);
extern void func_023D48(Player *player, int enable);

static __inline__ void SetHook(Player *player, int hook)
{
    player->object->model->hook = hook;
}

void func_1434C8(Pickup *pickup)
{
    char name[64];
    Config *config = pickup->config;
    int special = func_038A38((char *)&D_00235140);

    func_000378(pickup->slot, 1, (unsigned char)(special ^ 1));
    strncpy(name, func_1324B0(func_0001A8(pickup->slot)), sizeof(name));
    func_0A8D40(D_00391958, 0x22A, name, func_1324B0(func_000200(pickup->slot)), 0);
    func_0B9058(D_00391958, 0, 90);
    func_1332A0(D_0021A7F0);
    func_07D550(1.0f);
    D_002071B4 = 0;
    func_07C670(pickup, 1);
    if (!special) {
        if (!config->hidden_base)
            func_001138(0);
        D_00235140.mode = pickup->config->hidden_base ? 31 : 0;
        func_023D48(&D_00235140, 1);
        SetHook(&D_00235140, pickup->state->saved_hook);
    }
}
