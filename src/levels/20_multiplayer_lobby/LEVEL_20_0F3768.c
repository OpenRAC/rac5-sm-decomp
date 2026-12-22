/* RAC5 role
 * Symbol: func_0F3768
 * Name: OpenPlayerSetupScreen
 * Kind: inferred
 * Subsystem: Multiplayer / Player setup menu
 * Confidence: medium
 * Behavior: When the current screen is not 0x31 it copies the two
 *   17-character name lines of the selected player record into D_00205350 and
 *   D_00205368, clears two scroll counters and advances the entry list once
 *   for every base entry plus the count of that player. On screen 0x31 it only
 *   advances the list once for every base entry. In both cases it sets the
 *   state word to 9, the menu selection to 2 and clears three item flags.
 * Evidence: func_094BD0 returns the current screen number, func_0813D8
 *   copies the name text and func_0F3430 is called once per entry counted by
 *   D_00117344 and the player record. That this is the setup screen rather
 *   than another profile list is inferred from the record layout only.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F3768; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F3768 */
typedef struct {
    unsigned int mode;
    char name_lines[2][17];
    unsigned char unknown_26[2];
    unsigned int count;
    unsigned char unknown_2C[0x5CC];
} PlayerSetup;

typedef struct {
    unsigned char unknown[0x174];
    unsigned int player_index;
} SetupSelection;

typedef struct {
    unsigned char unknown[0xCC];
    unsigned char enabled;
} MenuItem;

typedef struct {
    unsigned char unknown[8];
    int selection;
} Menu;

typedef struct {
    PlayerSetup players[4];
} PlayerTable;

extern PlayerTable *D_00104198;
extern SetupSelection *D_00137A28;
extern unsigned int D_00117344;
extern unsigned int D_0011E220;
extern unsigned int D_0011E224;
extern MenuItem D_0011E240;
extern MenuItem D_0011E328;
extern Menu D_0011E5F8;
extern unsigned int D_0011E6A0;
extern unsigned int D_00205348;
extern char D_00205350[];
extern char D_00205368[];

extern char *func_0813D8(char *destination, const char *source, unsigned int count);
extern unsigned int func_094BD0(void);
extern void func_0EFF68(void);
extern void func_0F1418(void);
extern void func_0F3430(void);

void func_0F3768(void)
{
    if (func_094BD0() != 0x31) {
        const char *name;
        unsigned int index;
        func_0F1418();
        name = (const char *)D_00104198 + (D_00137A28->player_index * sizeof(PlayerSetup) + 4);
        func_0813D8(D_00205350, name, 17);
        name = (const char *)D_00104198 + (D_00137A28->player_index * sizeof(PlayerSetup) + 4);
        func_0813D8(D_00205368, name + 17, 17);
        D_0011E6A0 = 0;
        D_0011E220 = 0;
        func_0EFF68();

        for (index = 0; index < D_00117344 + D_00104198->players[D_00137A28->player_index].count; ++index)
            func_0F3430();
    } else {
        unsigned int index;

        func_0EFF68();
        for (index = 0; index < D_00117344; ++index)
            func_0F3430();
    }
    D_0011E240.enabled = 0;
    D_0011E328.enabled = 0;
    D_00205348 = 9;
    D_0011E224 = 0;
    D_0011E5F8.selection = 2;
}
