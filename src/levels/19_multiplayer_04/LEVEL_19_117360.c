/* RAC5 role
 * Symbol: func_117360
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
 * Evidence: func_117D98 fills a row of 48 words, func_119740 stores it per
 *   player and func_118700 computes a score from it; func_116D40 returns a
 *   name. func_079880 selects a player and func_079810 masks the button bits.
 *   That the screens are the end-of-game results is inferred from the score
 *   list; the meaning of the pages is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x117360; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x117360 */
typedef struct Player Player;

typedef struct {
    int w[48];
} Row;

extern int D_001D16A0;
extern Player *D_002DFE78[4];
extern int D_002DFE88;
extern char D_002DFF10[];
extern unsigned char D_001B9658;
extern int D_001B9510;

extern unsigned int strlen(const char *text);
extern void *memcpy(void *out, const void *in, unsigned int size);
extern int func_1135A8(void);
extern void func_119898(int page);
extern void func_117D98(Player *player, Row *row);
extern void func_119740(int slot, Row row);
extern float func_118700(Row row);
extern char *func_116D40(Player *player);
extern void func_11CCD0(const char *text);
extern int func_026C48(void);
extern int func_115D58(void);
extern int func_0188D8(int a);
extern int func_0AB0E0(int a, int b);
extern int func_0AB7E0(int a);
extern void func_079880(int player);
extern void func_079810(int button);
extern void func_118058(void);
extern void func_118CB0(void);
extern void func_0A5968(int player, int value);
extern void func_0A5B88(int player, int value);
extern void func_126070(int value);
extern void func_125C48(int value);

static __inline__ void ClearButtons(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        func_079880(i);
        func_079810(0x200);
    }
    func_079880(0);
}

void func_117360(void)
{
    Row row;
    Player *best[4];
    float top;
    unsigned int count;
    int length;
    int slot;
    unsigned int i;
    unsigned int j;

    switch (func_1135A8()) {
    case 0:
        if (D_001D16A0 == 0x10) {
            func_119898(0);
        } else if (D_001D16A0 == 0x11) {
            func_119898(3);
        } else if (D_001D16A0 == 0x12) {
            func_119898(5);
        } else if (D_001D16A0 == 0x13) {
            func_119898(4);
        }
        break;
    case 1:
        func_119898(1);
        break;
    case 2:
        func_119898(2);
        break;
    }
    top = -10000.0f;
    count = 0;
    length = 0;
    slot = 0;
    for (i = 0; i < 4; i++) {
        Player *player = D_002DFE78[i];

        if (player != 0) {
            float score;

            func_117D98(player, &row);
            func_119740(slot, row);
            score = func_118700(row);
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
        char *name = func_116D40(best[j]);

        if (name != 0) {
            int size;

            if (j != 0) {
                D_002DFF10[length++] = ',';
                D_002DFF10[length++] = ' ';
            }
            size = strlen(name);
            memcpy(&D_002DFF10[length], name, size);
            length += size;
        }
    }
    D_002DFF10[length] = 0;
    func_11CCD0(D_002DFF10);
    if (((int (*)(int a))func_026C48)(1)) {
        D_001B9658 = 1;
    }
    if (D_002DFE88 == 0) {
        unsigned int k;

        if (func_115D58()) {
            D_002DFE88 = 1;
            if (func_0188D8(6)) {
                func_0AB7E0(0x24);
                ClearButtons();
            } else {
                func_0AB0E0(0x24, 0);
            }
            func_118058();
        }
        func_118CB0();
        for (k = 0; k < 2; k++) {
            func_0A5968(k, 0x1E);
            if (D_001B9510 != 0) {
                D_001B9510--;
            } else {
                func_0A5B88(k, 0x1E);
                if (func_1135A8() == 2) {
                    func_126070(0x1E);
                } else if (func_1135A8() == 1) {
                    func_125C48(0x1E);
                }
            }
        }
    } else if (D_002DFE88 == 1) {
        ClearButtons();
    }
}
