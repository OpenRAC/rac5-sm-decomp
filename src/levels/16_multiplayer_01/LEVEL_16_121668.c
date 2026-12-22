/* RAC5 role
 * Symbol: func_121668
 * Name: OpenPlayerSetupScreen
 * Kind: inferred
 * Subsystem: Multiplayer / Player setup menu
 * Confidence: medium
 * Behavior: When the current screen is not 0x31 it copies the two
 *   17-character name lines of the selected player record into D_002E1E10 and
 *   D_002E1E28, clears two scroll counters and advances the entry list once
 *   for every base entry plus the count of that player. On screen 0x31 it only
 *   advances the list once for every base entry. In both cases it sets the
 *   state word to 9, the menu selection to 2 and clears three item flags.
 * Evidence: func_0AA6A0 returns the current screen number, func_096CE0
 *   copies the name text and func_121330 is called once per entry counted by
 *   D_001B4C84 and the player record. That this is the setup screen rather
 *   than another profile list is inferred from the record layout only.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x121668; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x121668 */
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

extern PlayerTable *D_001A1AB8;
extern SetupSelection *D_001E00A8;
extern unsigned int D_001B4C84;
extern unsigned int D_001BBB80;
extern unsigned int D_001BBB84;
extern MenuItem D_001BBBA0;
extern MenuItem D_001BBC88;
extern Menu D_001BBF58;
extern unsigned int D_001BC000;
extern unsigned int D_002E1E08;
extern char D_002E1E10[];
extern char D_002E1E28[];

extern char *func_096CE0(char *destination, const char *source, unsigned int count);
extern unsigned int func_0AA6A0(void);
extern void func_11DE68(void);
extern void func_11F318(void);
extern void func_121330(void);

void func_121668(void)
{
    if (func_0AA6A0() != 0x31) {
        const char *name;
        unsigned int index;
        func_11F318();
        name = (const char *)D_001A1AB8 + (D_001E00A8->player_index * sizeof(PlayerSetup) + 4);
        func_096CE0(D_002E1E10, name, 17);
        name = (const char *)D_001A1AB8 + (D_001E00A8->player_index * sizeof(PlayerSetup) + 4);
        func_096CE0(D_002E1E28, name + 17, 17);
        D_001BC000 = 0;
        D_001BBB80 = 0;
        func_11DE68();

        for (index = 0; index < D_001B4C84 + D_001A1AB8->players[D_001E00A8->player_index].count; ++index)
            func_121330();
    } else {
        unsigned int index;

        func_11DE68();
        for (index = 0; index < D_001B4C84; ++index)
            func_121330();
    }
    D_001BBBA0.enabled = 0;
    D_001BBC88.enabled = 0;
    D_002E1E08 = 9;
    D_001BBB84 = 0;
    D_001BBF58.selection = 2;
}
