/* RAC5 role
 * Symbol: func_0E94E8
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
 * Evidence: func_0E9BA8 fills a row of 48 words, func_0EB178 stores it per
 *   player and func_0EA270 computes a score from it; func_0E8EC8 returns a
 *   name. func_067008 selects a player and func_066F98 masks the button bits.
 *   That the screens are the end-of-game results is inferred from the score
 *   list; the meaning of the pages is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E94E8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E94E8 */
typedef struct Player Player;

typedef struct {
    int w[48];
} Row;

extern int D_00131510;
extern Player *D_00203250[4];
extern int D_00203260;
extern char D_002032E8[];
extern unsigned char D_0011AB80;
extern int D_0011AA38;

extern unsigned int strlen(const char *text);
extern void *memcpy(void *out, const void *in, unsigned int size);
extern int func_0E5970(void);
extern void func_0EB2D0(int page);
extern void func_0E9BA8(Player *player, Row *row);
extern void func_0EB178(int slot, Row row);
extern float func_0EA270(Row row);
extern char *func_0E8EC8(Player *player);
extern void func_0EE708(const char *text);
extern int func_023BA8(void);
extern int func_0E7EE0(void);
extern int func_016990(int a);
extern int func_095D38(int a, int b);
extern int func_096438(int a);
extern void func_067008(int player);
extern void func_066F98(int button);
extern void func_0E9E68(void);
extern void func_0EA820(void);
extern void func_090670(int player, int value);
extern void func_090870(int player, int value);
extern void func_0F77D0(int value);
extern void func_0F73E0(int value);

static __inline__ void ClearButtons(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        func_067008(i);
        func_066F98(0x200);
    }
    func_067008(0);
}

void func_0E94E8(void)
{
    Row row;
    Player *best[4];
    float top;
    unsigned int count;
    int length;
    int slot;
    unsigned int i;
    unsigned int j;

    switch (func_0E5970()) {
    case 0:
        if (D_00131510 == 0x10) {
            func_0EB2D0(0);
        } else if (D_00131510 == 0x11) {
            func_0EB2D0(3);
        } else if (D_00131510 == 0x12) {
            func_0EB2D0(5);
        } else if (D_00131510 == 0x13) {
            func_0EB2D0(4);
        }
        break;
    case 1:
        func_0EB2D0(1);
        break;
    case 2:
        func_0EB2D0(2);
        break;
    }
    top = -10000.0f;
    count = 0;
    length = 0;
    slot = 0;
    for (i = 0; i < 4; i++) {
        Player *player = D_00203250[i];

        if (player != 0) {
            float score;

            func_0E9BA8(player, &row);
            func_0EB178(slot, row);
            score = func_0EA270(row);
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
        char *name = func_0E8EC8(best[j]);

        if (name != 0) {
            int size;

            if (j != 0) {
                D_002032E8[length++] = ',';
                D_002032E8[length++] = ' ';
            }
            size = strlen(name);
            memcpy(&D_002032E8[length], name, size);
            length += size;
        }
    }
    D_002032E8[length] = 0;
    func_0EE708(D_002032E8);
    if (((int (*)(int a))func_023BA8)(1)) {
        D_0011AB80 = 1;
    }
    if (D_00203260 == 0) {
        unsigned int k;

        if (func_0E7EE0()) {
            D_00203260 = 1;
            if (func_016990(6)) {
                func_096438(0x24);
                ClearButtons();
            } else {
                func_095D38(0x24, 0);
            }
            func_0E9E68();
        }
        func_0EA820();
        for (k = 0; k < 2; k++) {
            func_090670(k, 0x1E);
            if (D_0011AA38 != 0) {
                D_0011AA38--;
            } else {
                func_090870(k, 0x1E);
                if (func_0E5970() == 2) {
                    func_0F77D0(0x1E);
                } else if (func_0E5970() == 1) {
                    func_0F73E0(0x1E);
                }
            }
        }
    } else if (D_00203260 == 1) {
        ClearButtons();
    }
}
