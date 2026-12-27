/* RAC5 role
 * Symbol: func_0D60B8
 * Name: HandlePauseChoiceInput
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Moves the cursor, exits on cancel or opens the selected prompt. Items 100
 *   and 101 choose messages 0x16D8 and 0x16D9 while item six changes pages.
 * Evidence: func_0D5FC8 opens the prompt. D_0020526C preserves which item was chosen
 *   for func_0D6020.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0D6F18
 */
typedef struct Item { char pad0[0xCC]; unsigned char enabled; char padCD[3]; int kind; } Item;
typedef struct Menu { Item **items; char pad4[4]; int cur; char padC[0x10]; int result; } Menu;

extern Menu D_00205538;
extern char D_001FCA30[];
extern char D_0020526C;
extern int func_088020(int a);
extern int func_0D6A68(void);
extern void func_0D6020(int a);
extern int func_0B6020(int a);
extern void func_01A828(int a, int b);
extern void func_0D5FC8(int a);
extern int func_0BBD30(void);
extern void func_0C94C8(int a);
extern int func_0BCA80(int a0);
extern int func_0B96A8(Menu *m, int a);
extern int func_0B2AB8(char *p);

void func_0D60B8(void)
{
    int flags;
    int k;
    Item *it;

    flags = func_088020(0x6B10);
    if (func_0D6A68()) {
        func_0D6020(flags);
    } else if (flags & 0x1008) {
        func_0B6020(0);
        goto cancel;
    } else if (flags & 0x4000) {
        if (D_00205538.items[D_00205538.cur]->enabled) {
            func_0B6020(1);
            if (D_00205538.items[D_00205538.cur]->kind == 0) {
cancel:
                func_0B6020(7);
                func_01A828(4, 0);
            } else {
                func_0B6020(6);
                it = D_00205538.items[D_00205538.cur];
                if (it->enabled) {
                    k = it->kind;
                    if (k == 0x64) {
                        D_0020526C = 1;
                        func_0D5FC8(0x16D8);
                    } else if (k == 0x65) {
                        D_0020526C = 0;
                        func_0D5FC8(0x16D9);
                    } else if (k == 6) {
                        func_0C94C8(func_0BBD30());
                        func_0BCA80(6);
                    }
                }
            }
        }
    } else {
        func_0B96A8(&D_00205538, flags);
    }
    D_00205538.result = func_0B2AB8(D_001FCA30);
}
