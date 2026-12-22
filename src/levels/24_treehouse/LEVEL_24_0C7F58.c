/* RAC5 role
 * Symbol: func_0C7F58
 * Name: SetUpUnlockListScreen
 * Kind: descriptive
 * Subsystem: Menu / Unlock list
 * Confidence: medium
 * Behavior: Prepares a menu screen that lists unlockable entries. Places its
 *   panel from layout entry 0x269, counts the set bits in six bytes of the
 *   saved data and stores the count in two globals. Then selects the two work
 *   buffers, builds the list and opens the screen's resource file into the
 *   first buffer.
 * Evidence: func_0A7F80 gives the layout rectangle and func_0A4C58
 *   initializes the panel. func_0C80D8 builds 25 entries and tests bits from
 *   the same six bytes, so a set bit is taken as an unlocked entry.
 *   func_1298D8 opens the file named by D_001E5090 in slot 0. What the entries
 *   are is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0C7F58; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0C7F58 */
/* USA LEVEL_02.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0D4FA0. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_002F8740;
extern const unsigned char *D_001C4C2C;
extern unsigned char D_002F8690;
extern unsigned int D_001C4C3C;
extern char *D_001D3A7C;
extern char D_001E5090[];

extern int func_0A7F80(int id, int *bounds, float offset);
extern int func_0A1EF8(int *bounds);
extern int func_0A1F28(char *bounds);
extern int func_0A1F58(int *bounds);
extern int func_0A2010(int *bounds);
extern void func_0A4C58(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_09FC58(int);
extern void func_0C80D8(void);
extern int func_1298D8(int, char *, char *);

void func_0C7F58(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_0A7F80(0x269, bounds, 0.0f);
    widget = &D_002F8740;
    x = func_0A1EF8(bounds);
    y = func_0A1F28((char *)bounds);
    width = func_0A1F58(bounds);
    height = func_0A2010(bounds);
    func_0A4C58(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_001C4C2C + 0x8c0;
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
    D_001C4C3C = count;
    D_002F8690 = count;

    first_table = func_09FC58(0);
    D_001D3A7C = func_09FC58(1) + 0x8000;
    func_0C80D8();
    func_1298D8(0, D_001E5090, first_table);
}
