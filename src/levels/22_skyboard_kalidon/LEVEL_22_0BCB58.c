/* RAC5 role
 * Symbol: func_0BCB58
 * Name: SetUpUnlockListScreen
 * Kind: descriptive
 * Subsystem: Menu / Unlock list
 * Confidence: medium
 * Behavior: Prepares a menu screen that lists unlockable entries. Places its
 *   panel from layout entry 0x269, counts the set bits in six bytes of the
 *   saved data and stores the count in two globals. Then selects the two work
 *   buffers, builds the list and opens the screen's resource file into the
 *   first buffer.
 * Evidence: func_09CD18 gives the layout rectangle and func_0999F0
 *   initializes the panel. func_0BCCD8 builds 25 entries and tests bits from
 *   the same six bytes, so a set bit is taken as an unlocked entry.
 *   func_10B2A8 opens the file named by D_00171790 in slot 0. What the entries
 *   are is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0BCB58; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0BCB58 */
/* USA LEVEL_02.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0D4FA0. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_00282440;
extern const unsigned char *D_0015332C;
extern unsigned char D_00282390;
extern unsigned int D_0015333C;
extern char *D_0016217C;
extern char D_00171790[];

extern int func_09CD18(int id, int *bounds, float offset);
extern int func_096C90(int *bounds);
extern int func_096CC0(char *bounds);
extern int func_096CF0(int *bounds);
extern int func_096DA8(int *bounds);
extern void func_0999F0(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_0949F0(int);
extern void func_0BCCD8(void);
extern int func_10B2A8(int, char *, char *);

void func_0BCB58(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_09CD18(0x269, bounds, 0.0f);
    widget = &D_00282440;
    x = func_096C90(bounds);
    y = func_096CC0((char *)bounds);
    width = func_096CF0(bounds);
    height = func_096DA8(bounds);
    func_0999F0(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_0015332C + 0x8c0;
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
    D_0015333C = count;
    D_00282390 = count;

    first_table = func_0949F0(0);
    D_0016217C = func_0949F0(1) + 0x8000;
    func_0BCCD8();
    func_10B2A8(0, D_00171790, first_table);
}
