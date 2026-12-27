/* LEVEL_16:0x116828 -- refreshes the two hint text lines when the selected entry changes and remembers the entry */
extern unsigned char D_0011AA16;
extern int D_0011AA18;
extern char D_00130960[];
extern char D_00130968[];
extern char D_00130980[];
extern char D_00202F48[];

extern unsigned int func_0E59A8(void);
extern unsigned char func_0E7DE0(void);
extern int func_0E8AE0(int index);
extern void *func_0E8EC8(void *a0);
extern char *func_0E2118(int key);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_092500(int index, char *name, int flag, int value);
extern unsigned int func_0E5970(void);
extern char *func_0E7CC0(int index);
extern void func_0925C8(void *first, void *second, void *third);
extern void func_092498(int index, int previous, int id);

/* Shows hint text id on one player's hint line after releasing the previous one. */
#define SHOW_HINT(index, previous, id) do { func_092498((index), (int)(previous), (id)); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 4 bytes shorter */

void func_0E7EF0(int entry)
{
    int i;
    int value;
    void *record;

    if (D_0011AA16 && entry == D_0011AA18)
        return;
    if (func_0E59A8() && entry != 0)
        return;
    if (func_0E7DE0() == 0) {
        value = func_0E8AE0(entry);
        record = value ? func_0E8EC8((void *)value) : 0;
        sprintf(D_00202F48, func_0E2118(0x18B1), record ? (char *)record : D_00130960);
        for (i = 0; i < 2; i++)
            func_092500(i, D_00202F48, 0, 0x4B);
    } else if (func_0E5970() == 1) {
        sprintf(D_00202F48, func_0E2118(0x18B1), func_0E7CC0(entry));
        func_0925C8(D_00202F48, 0, (void *)0x4B);
    } else {
        for (i = 0; i < 2; i++) {
            if (entry)
                SHOW_HINT(i, D_00130968, 0x18AD);
            else
                SHOW_HINT(i, D_00130980, 0x18AC);
        }
    }
    D_0011AA18 = entry;
    D_0011AA16 = 1;
}

/* RAC5 role
 * Symbol: func_0E7EF0
 * Name: AnnounceDomination
 * Kind: descriptive
 * Subsystem: Multiplayer / Lead announcement
 * Confidence: high
 * Behavior: Announces that one side dominates the match, unless this side
 *   was announced last. When every side is a single player, text 0x18B1 with
 *   the name of the leading player goes to both hint lines; in a team match
 *   of mode 1 the same text with the name of the team goes to the first
 *   hint line only. In the other modes both players hear and read that the
 *   blue or the red team is on fire. It then stores the side and sets the
 *   mark that something was announced.
 * Evidence: LEVEL_16:0x116070 calls it when one side has more than double
 *   the count of the other. D_001CF8F8 and D_001CF910 are mp09_blue_on_fire
 *   and mp08_red_on_fire. func_115498 tells whether teams play, func_112E00
 *   returns the mode, func_1161E0 and func_1165C8 find the first player of
 *   a side and his name, func_115350 gives a team name, func_10F330 a text,
 *   and func_0A7FD0 and func_0A8098 show a text on a hint line. When
 *   func_112E38 is not 0, only side 0 is announced; the reason is not
 *   established.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0E90C8
 */
