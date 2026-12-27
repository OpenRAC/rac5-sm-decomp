/* LEVEL_16:0x116828 -- refreshes the two hint text lines when the selected entry changes and remembers the entry */
extern unsigned char D_001B94EE;
extern int D_001B94F0;
extern char D_001D0AF0[];
extern char D_001D0AF8[];
extern char D_001D0B10[];
extern char D_002DFB70[];

extern unsigned int func_1135E0(void);
extern unsigned char func_115C10(void);
extern int func_116958(int index);
extern void *func_116D40(void *a0);
extern char *func_10F9D0(int key);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_0A78A8(int index, char *name, int flag, int value);
extern unsigned int func_1135A8(void);
extern char *func_115AC8(int index);
extern void func_0A7970(void *first, void *second, void *third);
extern void func_0A7820(int index, int previous, int id);

/* Shows hint text id on one player's hint line after releasing the previous one. */
#define SHOW_HINT(index, previous, id) do { func_0A7820((index), (int)(previous), (id)); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 4 bytes shorter */

void func_115D68(int entry)
{
    int i;
    int value;
    void *record;

    if (D_001B94EE && entry == D_001B94F0)
        return;
    if (func_1135E0() && entry != 0)
        return;
    if (func_115C10() == 0) {
        value = func_116958(entry);
        record = value ? func_116D40((void *)value) : 0;
        sprintf(D_002DFB70, func_10F9D0(0x18B1), record ? (char *)record : D_001D0AF0);
        for (i = 0; i < 2; i++)
            func_0A78A8(i, D_002DFB70, 0, 0x4B);
    } else if (func_1135A8() == 1) {
        sprintf(D_002DFB70, func_10F9D0(0x18B1), func_115AC8(entry));
        func_0A7970(D_002DFB70, 0, (void *)0x4B);
    } else {
        for (i = 0; i < 2; i++) {
            if (entry)
                SHOW_HINT(i, D_001D0AF8, 0x18AD);
            else
                SHOW_HINT(i, D_001D0B10, 0x18AC);
        }
    }
    D_001B94F0 = entry;
    D_001B94EE = 1;
}

/* RAC5 role
 * Symbol: func_115D68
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
 * Scope: SCES_550.19, LEVEL_19.REL + 0x116FA0
 */
