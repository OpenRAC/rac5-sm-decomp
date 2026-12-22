/* RAC5 role
 * Symbol: func_0331D0
 * Name: ResetPlayer
 * Kind: descriptive
 * Subsystem: Player / Setup
 * Confidence: high
 * Behavior: Clears a player record of 0x39F0 bytes and takes the first
 *   waiting slot of four, storing the slot and the slot number plus one. It
 *   then runs the settings setup, clears a group of state words, copies a
 *   start matrix, resets the control block and one cell of the item table for
 *   the slot. When a profile is loaded and its level entry exists, it sets the
 *   health and the maximum health to 100.
 * Evidence: func_033DC0 is the setup of the player's move settings,
 *   func_021A48 returns one cell of the 25-row table and func_0254D0 finds the
 *   entry of a limit table for a value of the profile. The fields at 0x96C and
 *   0x970 are the health and maximum health in LEVEL_04_165978. The meaning of
 *   the two flag bits and of most cleared words is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0331D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0331D0 */
typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    unsigned long low : 55;
    unsigned long bit55 : 1;
    unsigned long middle : 7;
    unsigned long bit63 : 1;
} Flags;

typedef struct {
    int action;
    char pad04[0xE - 4];
    unsigned char mode;
    char pad0F;
    int target;
    int timer;
} Control;

typedef struct {
    char pad000[0x80];
    Matrix matrix;
    char pad0C0[0xF4 - 0xC0];
    int number;
    int slot;
    char pad0FC[0x598 - 0xFC];
    int f598;
    int f59C;
    int f5A0;
    int f5A4;
    int f5A8;
    int f5AC;
    int f5B0;
    int f5B4;
    int items[6];
    char pad5D0[8];
    int f5D8;
    int f5DC;
    int f5E0;
    int f5E4;
    int f5E8;
    char pad5EC[0x960 - 0x5EC];
    Flags flags;
    char pad968[4];
    float health;
    float max_health;
    char pad974[0xFC8 - 0x974];
    int fFC8;
    char padFCC[4];
    Control control;
    char padFE8[0x39F0 - 0xFE8];
} Player;

typedef struct {
    char pad0000[0x1C74];
    unsigned int points;
} Profile;

typedef struct {
    Profile *data;
} ProfileRef;

typedef struct {
    char pad00[0x40];
    int value;
    char pad44[0x10];
} Cell;

typedef struct Level Level;

extern unsigned char D_00195718[4];
extern Matrix D_001C0100;
extern ProfileRef D_001950B4;

extern void *memset(void *p, int value, unsigned int size);
extern void func_0202F0(Player *player);
extern Cell *func_021A48(unsigned int row, int column);
extern Level *func_0254D0(unsigned int value);
extern void func_033DC0(Player *player);

static __inline__ void ResetControl(Control *control, int target)
{
    control->mode = 2;
    control->target = target;
    control->timer = 0;
}

void func_0331D0(Player *player)
{
    Control *control;
    unsigned int slot;
    unsigned int i;

    memset(player, 0, sizeof(Player));
    for (slot = 0; slot < 4; slot++) {
        if (D_00195718[slot]) {
            player->slot = slot;
            player->number = slot + 1;
            D_00195718[slot] = 0;
            break;
        }
    }
    control = &player->control;
    func_033DC0(player);
    player->f59C = 0;
    player->f5A4 = 0;
    player->f5A8 = 0;
    for (i = 0; i < 6; i++)
        player->items[i] = 0;
    player->f5A0 = 0;
    player->f5AC = 0;
    player->f5B0 = 0;
    player->f5B4 = 0;
    player->f5D8 = 0;
    player->f598 = 0;
    player->f5DC = 0;
    player->f5E0 = 0;
    player->f5E4 = 0;
    player->f5E8 = 0;
    player->flags.bit55 = 0;
    player->flags.bit63 = 1;
    player->matrix = D_001C0100;
    func_0202F0(player);
    func_021A48(12, player->slot)->value = 0;
    ResetControl(control, player->f59C);
    player->control.action = 0;
    if (D_001950B4.data != 0) {
        if (func_0254D0(D_001950B4.data->points) != 0) {
            player->fFC8 = 0;
            player->health = 100.0f;
            player->max_health = 100.0f;
        } else {
            player->fFC8 = 0;
        }
    }
}
