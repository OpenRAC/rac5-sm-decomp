/* RAC5 role
 * Symbol: func_149A50
 * Name: CompleteArmorPickup
 * Kind: descriptive
 * Subsystem: Pickups / ArmorPickup
 * Confidence: high
 * Behavior: Completes the armor pickup. It unlocks the armor piece of the
 *   pickup, builds the message 0x22A from the two names of the piece and shows
 *   it for 90 frames, starts a save, clears D_0021C17C and removes the pickup.
 *   Unless the player was in one of two special modes, it then ends the
 *   pick-up scene: the mode of the player becomes 31 or 0 by a flag of the
 *   configuration, the player is enabled again and its saved update hook is
 *   restored.
 * Evidence: The update callback of the class ArmorPickup calls it when the
 *   pick-up animation has ended. func_138860 returns a name string,
 *   func_0AF650 formats a message, func_139650 starts a save operation, and
 *   the stored word at 0x84 is the hook that the update callback replaced. The
 *   meaning of the configuration flag is inferred.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x149A50; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x149A50 */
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

extern Player D_0024C650;
extern char D_003A8E68[];
extern int D_0022F770;
extern int D_0021C17C;

extern char *strncpy(char *dst, const char *src, unsigned int size);

extern int func_03D480(char *object);
extern int func_000378(int slot, int value, int flag);
extern int func_0001A8(int slot);
extern int func_000200(int slot);
extern char *func_138860(int key);
extern int func_0AF650(char *dst, int message, char *first, char *second, char *third);
extern void func_0BF968(char *text, int flag, int frames);
extern int func_139650(int slot);
extern void func_083E20(float value);
extern void func_082F58(Pickup *pickup, int notify);
extern void func_001138(int index);
extern void func_0246A8(Player *player, int enable);

static __inline__ void SetHook(Player *player, int hook)
{
    player->object->model->hook = hook;
}

void func_149A50(Pickup *pickup)
{
    char name[64];
    Config *config = pickup->config;
    int special = func_03D480((char *)&D_0024C650);

    func_000378(pickup->slot, 1, (unsigned char)(special ^ 1));
    strncpy(name, func_138860(func_0001A8(pickup->slot)), sizeof(name));
    func_0AF650(D_003A8E68, 0x22A, name, func_138860(func_000200(pickup->slot)), 0);
    func_0BF968(D_003A8E68, 0, 90);
    func_139650(D_0022F770);
    func_083E20(1.0f);
    D_0021C17C = 0;
    func_082F58(pickup, 1);
    if (!special) {
        if (!config->hidden_base)
            func_001138(0);
        D_0024C650.mode = pickup->config->hidden_base ? 31 : 0;
        func_0246A8(&D_0024C650, 1);
        SetHook(&D_0024C650, pickup->state->saved_hook);
    }
}
