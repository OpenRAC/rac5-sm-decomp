/* RAC5 role
 * Symbol: func_121090
 * Name: OpenPlayerSetupScreen
 * Kind: inferred
 * Subsystem: Multiplayer / Player setup menu
 * Confidence: medium
 * Behavior: When the current screen is not 0x31 it copies the two
 *   17-character name lines of the selected player record into D_002D3110 and
 *   D_002D3128, clears two scroll counters and advances the entry list once
 *   for every base entry plus the count of that player. On screen 0x31 it only
 *   advances the list once for every base entry. In both cases it sets the
 *   state word to 9, the menu selection to 2 and clears three item flags.
 * Evidence: func_0A9BE0 returns the current screen number, func_0961D8
 *   copies the name text and func_120D58 is called once per entry counted by
 *   D_001A8284 and the player record. That this is the setup screen rather
 *   than another profile list is inferred from the record layout only.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x121090; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x121090 */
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

extern PlayerTable *D_001950B8;
extern SetupSelection *D_001D13A8;
extern unsigned int D_001A8284;
extern unsigned int D_001AF178;
extern unsigned int D_001AF17C;
extern MenuItem D_001AF198;
extern MenuItem D_001AF280;
extern Menu D_001AF550;
extern unsigned int D_001AF5F8;
extern unsigned int D_002D3108;
extern char D_002D3110[];
extern char D_002D3128[];

extern char *func_0961D8(char *destination, const char *source, unsigned int count);
extern unsigned int func_0A9BE0(void);
extern void func_11D890(void);
extern void func_11ED40(void);
extern void func_120D58(void);

void func_121090(void)
{
    if (func_0A9BE0() != 0x31) {
        const char *name;
        unsigned int index;
        func_11ED40();
        name = (const char *)D_001950B8 + (D_001D13A8->player_index * sizeof(PlayerSetup) + 4);
        func_0961D8(D_002D3110, name, 17);
        name = (const char *)D_001950B8 + (D_001D13A8->player_index * sizeof(PlayerSetup) + 4);
        func_0961D8(D_002D3128, name + 17, 17);
        D_001AF5F8 = 0;
        D_001AF178 = 0;
        func_11D890();

        for (index = 0; index < D_001A8284 + D_001950B8->players[D_001D13A8->player_index].count; ++index)
            func_120D58();
    } else {
        unsigned int index;

        func_11D890();
        for (index = 0; index < D_001A8284; ++index)
            func_120D58();
    }
    D_001AF198.enabled = 0;
    D_001AF280.enabled = 0;
    D_002D3108 = 9;
    D_001AF17C = 0;
    D_001AF550.selection = 2;
}
