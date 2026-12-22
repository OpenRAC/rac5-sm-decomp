/* RAC5 role
 * Symbol: func_1159C0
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
 * Evidence: func_116418 fills a row of 48 words, func_117DC0 stores it per
 *   player and func_116D80 computes a score from it; func_115370 returns a
 *   name. func_078D18 selects a player and func_078CA8 masks the button bits.
 *   That the screens are the end-of-game results is inferred from the score
 *   list; the meaning of the pages is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1159C0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x1159C0 */
typedef struct Player Player;

typedef struct {
    int w[48];
} Row;

extern int D_001D1A20;
extern Player *D_002E0078[4];
extern int D_002E0088;
extern char D_002E0110[];
extern unsigned char D_001B9960;
extern int D_001B9818;

extern unsigned int strlen(const char *text);
extern void *memcpy(void *out, const void *in, unsigned int size);
extern int func_111BB8(void);
extern void func_117F18(int page);
extern void func_116418(Player *player, Row *row);
extern void func_117DC0(int slot, Row row);
extern float func_116D80(Row row);
extern char *func_115370(Player *player);
extern void func_11B350(const char *text);
extern int func_026650(void);
extern int func_114388(void);
extern int func_018220(int a);
extern int func_0AA7E0(int a, int b);
extern int func_0AAEE0(int a);
extern void func_078D18(int player);
extern void func_078CA8(int button);
extern void func_1166D8(void);
extern void func_117330(void);
extern void func_0A5068(int player, int value);
extern void func_0A5288(int player, int value);
extern void func_1247C0(int value);
extern void func_124398(int value);

static __inline__ void ClearButtons(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        func_078D18(i);
        func_078CA8(0x200);
    }
    func_078D18(0);
}

void func_1159C0(void)
{
    Row row;
    Player *best[4];
    float top;
    unsigned int count;
    int length;
    int slot;
    unsigned int i;
    unsigned int j;

    switch (func_111BB8()) {
    case 0:
        if (D_001D1A20 == 0x10) {
            func_117F18(0);
        } else if (D_001D1A20 == 0x11) {
            func_117F18(3);
        } else if (D_001D1A20 == 0x12) {
            func_117F18(5);
        } else if (D_001D1A20 == 0x13) {
            func_117F18(4);
        }
        break;
    case 1:
        func_117F18(1);
        break;
    case 2:
        func_117F18(2);
        break;
    }
    top = -10000.0f;
    count = 0;
    length = 0;
    slot = 0;
    for (i = 0; i < 4; i++) {
        Player *player = D_002E0078[i];

        if (player != 0) {
            float score;

            func_116418(player, &row);
            func_117DC0(slot, row);
            score = func_116D80(row);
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
        char *name = func_115370(best[j]);

        if (name != 0) {
            int size;

            if (j != 0) {
                D_002E0110[length++] = ',';
                D_002E0110[length++] = ' ';
            }
            size = strlen(name);
            memcpy(&D_002E0110[length], name, size);
            length += size;
        }
    }
    D_002E0110[length] = 0;
    func_11B350(D_002E0110);
    if (((int (*)(int a))func_026650)(1)) {
        D_001B9960 = 1;
    }
    if (D_002E0088 == 0) {
        unsigned int k;

        if (func_114388()) {
            D_002E0088 = 1;
            if (func_018220(6)) {
                func_0AAEE0(0x24);
                ClearButtons();
            } else {
                func_0AA7E0(0x24, 0);
            }
            func_1166D8();
        }
        func_117330();
        for (k = 0; k < 2; k++) {
            func_0A5068(k, 0x1E);
            if (D_001B9818 != 0) {
                D_001B9818--;
            } else {
                func_0A5288(k, 0x1E);
                if (func_111BB8() == 2) {
                    func_1247C0(0x1E);
                } else if (func_111BB8() == 1) {
                    func_124398(0x1E);
                }
            }
        }
    } else if (D_002E0088 == 1) {
        ClearButtons();
    }
}
