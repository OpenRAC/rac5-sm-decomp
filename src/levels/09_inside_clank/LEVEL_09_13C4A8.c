/* RAC5 role
 * Symbol: func_13C4A8
 * Name: CompleteArmorPickup
 * Kind: descriptive
 * Subsystem: Pickups / ArmorPickup
 * Confidence: high
 * Behavior: Completes the armor pickup. It unlocks the armor piece of the
 *   pickup, builds the message 0x22A from the two names of the piece and shows
 *   it for 90 frames, starts a save, clears D_001F0CB4 and removes the pickup.
 *   Unless the player was in one of two special modes, it then ends the
 *   pick-up scene: the mode of the player becomes 31 or 0 by a flag of the
 *   configuration, the player is enabled again and its saved update hook is
 *   restored.
 * Evidence: The update callback of the class ArmorPickup calls it when the
 *   pick-up animation has ended. func_12B448 returns a name string,
 *   func_0A5FF0 formats a message, func_12C238 starts a save operation, and
 *   the stored word at 0x84 is the hook that the update callback replaced. The
 *   meaning of the configuration flag is inferred.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x13C4A8; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x13C4A8 */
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

extern Player D_0021C8C0;
extern char D_003790D8[];
extern int D_002043F0;
extern int D_001F0CB4;

extern char *strncpy(char *dst, const char *src, unsigned int size);

extern int func_035240(char *object);
extern int func_000378(int slot, int value, int flag);
extern int func_0001A8(int slot);
extern int func_000200(int slot);
extern char *func_12B448(int key);
extern int func_0A5FF0(char *dst, int message, char *first, char *second, char *third);
extern void func_0B6308(char *text, int flag, int frames);
extern int func_12C238(int slot);
extern void func_079FD0(float value);
extern void func_079108(Pickup *pickup, int notify);
extern void func_001138(int index);
extern void func_022ED8(Player *player, int enable);

static __inline__ void SetHook(Player *player, int hook)
{
    player->object->model->hook = hook;
}

void func_13C4A8(Pickup *pickup)
{
    char name[64];
    Config *config = pickup->config;
    int special = func_035240((char *)&D_0021C8C0);

    func_000378(pickup->slot, 1, (unsigned char)(special ^ 1));
    strncpy(name, func_12B448(func_0001A8(pickup->slot)), sizeof(name));
    func_0A5FF0(D_003790D8, 0x22A, name, func_12B448(func_000200(pickup->slot)), 0);
    func_0B6308(D_003790D8, 0, 90);
    func_12C238(D_002043F0);
    func_079FD0(1.0f);
    D_001F0CB4 = 0;
    func_079108(pickup, 1);
    if (!special) {
        if (!config->hidden_base)
            func_001138(0);
        D_0021C8C0.mode = pickup->config->hidden_base ? 31 : 0;
        func_022ED8(&D_0021C8C0, 1);
        SetHook(&D_0021C8C0, pickup->state->saved_hook);
    }
}
