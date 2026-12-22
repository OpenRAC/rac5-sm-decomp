/* RAC5 role
 * Symbol: func_0C5448
 * Name: SetUpUnlockListScreen
 * Kind: descriptive
 * Subsystem: Menu / Unlock list
 * Confidence: medium
 * Behavior: Prepares a menu screen that lists unlockable entries. Places its
 *   panel from layout entry 0x269, counts the set bits in six bytes of the
 *   saved data and stores the count in two globals. Then selects the two work
 *   buffers, builds the list and opens the screen's resource file into the
 *   first buffer.
 * Evidence: func_0A5478 gives the layout rectangle and func_0A2150
 *   initializes the panel. func_0C55C8 builds 25 entries and tests bits from
 *   the same six bytes, so a set bit is taken as an unlocked entry.
 *   func_125550 opens the file named by D_001E7490 in slot 0. What the entries
 *   are is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0C5448; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0C5448 */
/* USA LEVEL_02.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0D4FA0. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_002FDCC0;
extern const unsigned char *D_001C73AC;
extern unsigned char D_002FDC10;
extern unsigned int D_001C73BC;
extern char *D_001D61FC;
extern char D_001E7490[];

extern int func_0A5478(int id, int *bounds, float offset);
extern int func_09F3F0(int *bounds);
extern int func_09F420(char *bounds);
extern int func_09F450(int *bounds);
extern int func_09F508(int *bounds);
extern void func_0A2150(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_09D150(int);
extern void func_0C55C8(void);
extern int func_125550(int, char *, char *);

void func_0C5448(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_0A5478(0x269, bounds, 0.0f);
    widget = &D_002FDCC0;
    x = func_09F3F0(bounds);
    y = func_09F420((char *)bounds);
    width = func_09F450(bounds);
    height = func_09F508(bounds);
    func_0A2150(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_001C73AC + 0x8c0;
    count = 0;
    i = 0x77;
    do {
        unsigned char bit = 1;
        unsigned int next = i + 1;
        do {
            if (flags[i] & bit)
                ++count;
            bit <<= 1;
        } while (bit);
        i = next;
    } while (i < 0x7d);
    D_001C73BC = count;
    D_002FDC10 = count;

    first_table = func_09D150(0);
    D_001D61FC = func_09D150(1) + 0x8000;
    func_0C55C8();
    func_125550(0, D_001E7490, first_table);
}
