/* RAC5 role
 * Symbol: func_116348
 * Name: UpdateResultScreens
 * Kind: inferred
 * Subsystem: Multiplayer / Result screens
 * Confidence: medium
 * Behavior: Per-frame update of the screens shown at the end of a
 *   multiplayer game. It sets the page number from the mode and the level,
 *   builds a statistics row for each of up to four players, and finds the
 *   players with the highest score. Their names are joined with commas into
 *   the caption. In state 0 it changes to state 1 when a flag is set, clears
 *   one button of both players and starts the closing sequence; a countdown
 *   then drives an effect for each player. In state 1 it only clears the
 *   button.
 * Evidence: func_116DA0 fills a row of 48 words, func_118748 stores it per
 *   player and func_117708 computes a score from it; func_115D28 returns a
 *   name. func_079E10 selects a player and func_079DA0 masks the button bits.
 *   That the screens are the end-of-game results is inferred from the score
 *   list; the meaning of the pages is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x116348; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x116348 */
typedef struct Player Player;

typedef struct {
    int w[48];
} Row;

extern int D_001C3920;
extern Player *D_002D0FF8[4];
extern int D_002D1008;
extern char D_002D1090[];
extern unsigned char D_001ABAD8;
extern int D_001AB990;

extern unsigned int strlen(const char *text);
extern void *memcpy(void *out, const void *in, unsigned int size);
extern int func_112590(void);
extern void func_1188A0(int page);
extern void func_116DA0(Player *player, Row *row);
extern void func_118748(int slot, Row row);
extern float func_117708(Row row);
extern char *func_115D28(Player *player);
extern void func_11BCD8(const char *text);
extern int func_026A20(void);
extern int func_114D40(void);
extern int func_018558(int a);
extern int func_0AAD48(int a, int b);
extern int func_0AB448(int a);
extern void func_079E10(int player);
extern void func_079DA0(int button);
extern void func_117060(void);
extern void func_117CB8(void);
extern void func_0A55D0(int player, int value);
extern void func_0A57F0(int player, int value);
extern void func_125130(int value);
extern void func_124D08(int value);

static __inline__ void ClearButtons(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        func_079E10(i);
        func_079DA0(0x200);
    }
    func_079E10(0);
}

void func_116348(void)
{
    Row row;
    Player *best[4];
    float top;
    unsigned int count;
    int length;
    int slot;
    unsigned int i;
    unsigned int j;

    switch (func_112590()) {
    case 0:
        if (D_001C3920 == 0x10) {
            func_1188A0(0);
        } else if (D_001C3920 == 0x11) {
            func_1188A0(3);
        } else if (D_001C3920 == 0x12) {
            func_1188A0(5);
        } else if (D_001C3920 == 0x13) {
            func_1188A0(4);
        }
        break;
    case 1:
        func_1188A0(1);
        break;
    case 2:
        func_1188A0(2);
        break;
    }
    top = -10000.0f;
    count = 0;
    length = 0;
    slot = 0;
    for (i = 0; i < 4; i++) {
        Player *player = D_002D0FF8[i];

        if (player != 0) {
            float score;

            func_116DA0(player, &row);
            func_118748(slot, row);
            score = func_117708(row);
            if (score > top) {
                top = score;
                best[0] = player;
                count = 1;
            } else if (score == top) {
                best[count++] = player;
            }
            slot++;
        }
    }
    for (j = 0; j < count; j++) {
        char *name = func_115D28(best[j]);

        if (name != 0) {
            int size;

            if (j != 0) {
                D_002D1090[length++] = ',';
                D_002D1090[length++] = ' ';
            }
            size = strlen(name);
            memcpy(&D_002D1090[length], name, size);
            length += size;
        }
    }
    D_002D1090[length] = 0;
    func_11BCD8(D_002D1090);
    if (((int (*)(int a))func_026A20)(1)) {
        D_001ABAD8 = 1;
    }
    if (D_002D1008 == 0) {
        unsigned int k;

        if (func_114D40()) {
            D_002D1008 = 1;
            if (func_018558(6)) {
                func_0AB448(0x24);
                ClearButtons();
            } else {
                func_0AAD48(0x24, 0);
            }
            func_117060();
        }
        func_117CB8();
        for (k = 0; k < 2; k++) {
            func_0A55D0(k, 0x1E);
            if (D_001AB990 != 0) {
                D_001AB990--;
            } else {
                func_0A57F0(k, 0x1E);
                if (func_112590() == 2) {
                    func_125130(0x1E);
                } else if (func_112590() == 1) {
                    func_124D08(0x1E);
                }
            }
        }
    } else if (D_002D1008 == 1) {
        ClearButtons();
    }
}
