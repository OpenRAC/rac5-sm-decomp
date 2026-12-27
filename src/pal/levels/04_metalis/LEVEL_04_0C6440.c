/* RAC5 role
 * Symbol: func_0C6440
 * Name: HandleConfirmationMenuInput
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Routes input to an open dialog or moves the menu cursor. Confirming enabled
 *   items 100 and 101 opens prompt 0x16D8 or 0x16D9, while cancel and item zero leave.
 * Evidence: func_0DC318 tests the dialog and func_0C6330 opens it. D_00217FA4 records
 *   which action to take.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0C70E0
 */
typedef struct Item { char pad0[0xCC]; unsigned char enabled; char padCD[3]; int kind; } Item;
typedef struct Menu { Item **items; char pad4[4]; int cur; char padC[0x10]; int result; } Menu;

extern Menu D_00218188;
extern char D_00215EF0[];
extern char D_00217FA4;
extern int func_08B2B8(int a);
extern int func_14ED08(void);
extern int func_0DC318(void);
extern void func_0C6388(void);
extern int func_0BB828(int a);
extern void func_01A4A8(int a, int b);
extern void func_0C6330(int a);
extern int func_0BEE88(Menu *m, int a);
extern int func_0B8068(char *p);

void func_0C6440(void)
{
    int flags;
    int k;
    Item *it;
    Menu *m;

    m = &D_00218188;
    flags = func_08B2B8(0x6B10);
    func_14ED08();
    if (func_0DC318()) {
        ((void (*)(int a))func_0C6388)(flags);
    } else if (flags & 0x1008) {
        func_0BB828(0);
        goto cancel;
    } else if (flags & 0x4000) {
        if (m->items[m->cur]->enabled) {
            func_0BB828(1);
            if (m->items[m->cur]->kind == 0) {
cancel:
                func_0BB828(7);
                func_01A4A8(4, 0);
            } else {
                func_0BB828(6);
                it = m->items[m->cur];
                if (it->enabled) {
                    k = it->kind;
                    if (k == 0x64) {
                        D_00217FA4 = 1;
                        func_0C6330(0x16D8);
                    } else if (k == 0x65) {
                        D_00217FA4 = 0;
                        func_0C6330(0x16D9);
                    }
                }
            }
        }
    } else {
        func_0BEE88(m, flags);
    }
    m->result = func_0B8068(D_00215EF0);
}
