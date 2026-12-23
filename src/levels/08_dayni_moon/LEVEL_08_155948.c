/* RAC5 role
 * Symbol: func_155948
 * Name: CompleteArmorPickup
 * Kind: descriptive
 * Subsystem: Pickups / ArmorPickup
 * Confidence: high
 * Behavior: Completes the armor pickup. It unlocks the armor piece of the
 *   pickup, builds the message 0x22A from the two names of the piece and shows
 *   it for 90 frames, starts a save, clears D_0025039C and removes the pickup.
 *   Unless the player was in one of two special modes, it then ends the
 *   pick-up scene: the mode of the player becomes 31 or 0 by a flag of the
 *   configuration, the player is enabled again and its saved update hook is
 *   restored.
 * Evidence: The update callback of the class ArmorPickup calls it when the
 *   pick-up animation has ended. func_1439E8 returns a name string,
 *   func_0B3678 formats a message, func_1447D8 starts a save operation, and
 *   the stored word at 0x84 is the hook that the update callback replaced. The
 *   meaning of the configuration flag is inferred.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x155948; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x155948 */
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

extern Player D_002843D0;
extern char D_003E0C68[];
extern int D_00264470;
extern int D_0025039C;

extern char *strncpy(char *dst, const char *src, unsigned int size);

extern int func_03DB08(char *object);
extern int func_000378(int slot, int value, int flag);
extern int func_0001A8(int slot);
extern int func_000200(int slot);
extern char *func_1439E8(int key);
extern int func_0B3678(char *dst, int message, char *first, char *second, char *third);
extern void func_0C3F48(char *text, int flag, int frames);
extern int func_1447D8(int slot);
extern void func_0854C0(float value);
extern void func_0845F8(Pickup *pickup, int notify);
extern void func_001138(int index);
extern void func_024460(Player *player, int enable);

static __inline__ void SetHook(Player *player, int hook)
{
    player->object->model->hook = hook;
}

void func_155948(Pickup *pickup)
{
    char name[64];
    Config *config = pickup->config;
    int special = func_03DB08((char *)&D_002843D0);

    func_000378(pickup->slot, 1, (unsigned char)(special ^ 1));
    strncpy(name, func_1439E8(func_0001A8(pickup->slot)), sizeof(name));
    func_0B3678(D_003E0C68, 0x22A, name, func_1439E8(func_000200(pickup->slot)), 0);
    func_0C3F48(D_003E0C68, 0, 90);
    func_1447D8(D_00264470);
    func_0854C0(1.0f);
    D_0025039C = 0;
    func_0845F8(pickup, 1);
    if (!special) {
        if (!config->hidden_base)
            func_001138(0);
        D_002843D0.mode = pickup->config->hidden_base ? 31 : 0;
        func_024460(&D_002843D0, 1);
        SetHook(&D_002843D0, pickup->state->saved_hook);
    }
}
