/* RAC5 role
 * Symbol: func_0C2C88
 * Name: HandleConfirmationMenuInput
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Routes input to an open dialog or moves the menu cursor. Confirming enabled
 *   items 100 and 101 opens prompt 0x16D8 or 0x16D9, while cancel and item zero leave.
 * Evidence: func_0D8AC8 tests the dialog and func_0C2B78 opens it. D_00212DE4 records
 *   which action to take.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0C3928
 */
typedef struct Item { char pad0[0xCC]; unsigned char enabled; char padCD[3]; int kind; } Item;
typedef struct Menu { Item **items; char pad4[4]; int cur; char padC[0x10]; int result; } Menu;

extern Menu D_00212FC8;
extern char D_00210D30[];
extern char D_00212DE4;
extern int func_08A0F0(int a);
extern int func_138DF8(void);
extern int func_0D8AC8(void);
extern void func_0C2BD0(void);
extern int func_0B8080(int a);
extern void func_01AEE8(int a, int b);
extern void func_0C2B78(int a);
extern int func_0BB708(Menu *m, int a);
extern int func_0B4B18(char *p);

void func_0C2C88(void)
{
    int flags;
    int k;
    Item *it;
    Menu *m;

    m = &D_00212FC8;
    flags = func_08A0F0(0x6B10);
    func_138DF8();
    if (func_0D8AC8()) {
        ((void (*)(int a))func_0C2BD0)(flags);
    } else if (flags & 0x1008) {
        func_0B8080(0);
        goto cancel;
    } else if (flags & 0x4000) {
        if (m->items[m->cur]->enabled) {
            func_0B8080(1);
            if (m->items[m->cur]->kind == 0) {
cancel:
                func_0B8080(7);
                func_01AEE8(4, 0);
            } else {
                func_0B8080(6);
                it = m->items[m->cur];
                if (it->enabled) {
                    k = it->kind;
                    if (k == 0x64) {
                        D_00212DE4 = 1;
                        func_0C2B78(0x16D8);
                    } else if (k == 0x65) {
                        D_00212DE4 = 0;
                        func_0C2B78(0x16D9);
                    }
                }
            }
        }
    } else {
        func_0BB708(m, flags);
    }
    m->result = func_0B4B18(D_00210D30);
}
