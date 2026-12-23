/* RAC5 role
 * Symbol: func_140140
 * Name: UpdateTimedPickupPrompts
 * Kind: inferred
 * Subsystem: HUD / Pickup prompts
 * Confidence: medium
 * Behavior: Does nothing unless the holder's record has prompt flags. With
 *   flag 1 and the record's owner equal to the active player it issues the
 *   first message; with flag 2 and a passing owner check it runs the owner's
 *   reset, issues the second message unless the mode kind is 2, and updates
 *   the owner's gauge with the elapsed fraction of the record's duration and
 *   the icon of one of three stages.
 * Evidence: func_0A2180 receives the player number minus one, a message
 *   table and a key, and func_0A4BD8 stores an icon, a flag and a fraction in
 *   that player's slot. The icon comes from D_001BD7A8, indexed by three times
 *   the fraction; what the timed record stands for is unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x140140; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x140140 */
typedef struct {
    char pad_00[0xF4];
    int player_number;
} Player;

typedef struct {
    Player *owner;
    char pad_04[4];
    float elapsed;
    float duration;
    char pad_10[0x2C];
    int prompts;
} Pickup;

typedef struct {
    char pad_00[0x58];
    Pickup *pickup;
} Holder;

typedef struct {
    char pad_00[0x24];
    int kind;
} GameMode;

typedef struct {
    int icon;
    int pad_04[3];
} GaugeStage;

extern GameMode *D_001A1AB4;
extern char D_001D33D8[];
extern char D_001D33F0[];
extern GaugeStage D_001BD7A8[];
extern int func_0A2180(unsigned int mode, void *first, int second, unsigned int third);
extern int func_05D640(char *object);
extern void func_037D78(Player *player);
extern void func_0A4BD8(int slot, int icon, unsigned char flag, float fraction);

void func_140140(Holder *holder, Player **active)
{
    Pickup *pickup = holder->pickup;
    float limit;
    float fraction;

    if (pickup->prompts == 0)
        return;
    if (pickup->prompts & 1) {
        if (pickup->owner == *active)
            func_0A2180(pickup->owner->player_number - 1, D_001D33D8, -0x89, 0xFFFFFFFFu);
    }
    if (pickup->prompts & 2) {
        if (pickup->owner == *active && func_05D640((char *)pickup->owner) != 0) {
            func_037D78(*active);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                if ((D_001A1AB4->kind ^ 2) != 0)
                    func_0A2180((*active)->player_number - 1, D_001D33F0, -0x8A, 0xFFFFFFFFu);
            } while (0);
            limit = pickup->duration - 0.1f;
            fraction = (pickup->duration - pickup->elapsed) / limit;
            func_0A4BD8(pickup->owner->player_number - 1,
                        D_001BD7A8[(int)(fraction * 3.0f)].icon, 3, fraction);
        }
    }
}
