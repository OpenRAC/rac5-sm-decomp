/* USA LEVEL_01.REL:0x0C75F8. Retained C hypothesis.
 * GNU EE (pinned, gnu-ee-trial) links 560 bytes against 644.
 * First differing word at +0x28 in the linked body.
 * Reopen with the two recovery paths kept distinct. The first source trial
 * merges them and eliminates 84 bytes.
 */
extern int func_132BF8(int);
extern int func_132DE0(int);
extern int func_132ED8(void);
extern unsigned int func_132E00(void);
extern int func_132EF8(void);
extern void func_1356C8(int *, int);
extern void func_1356E0(int *, int);
extern char *func_1324B0(int);
extern unsigned int func_088020(int);
extern int func_0B6020(int);
extern void func_0B2BE0(char *);

extern int D_00200B9C;
extern unsigned char D_00200BB0;
extern char D_00200BD8[];
extern int D_00200C14;
extern char *D_00200C24;
extern int D_00200C28;
extern int D_00200C2C;

void func_0C75F8(int *menu)
{
    int action;
    int message_id;
    unsigned int buttons;
    char *message;

    if (func_132BF8(1)) {
        func_1356C8(menu, 0x1c);
        return;
    }
    if (!func_132DE0(0)) {
        func_1356E0(menu, 0x1a);
        return;
    }
    if (!func_132ED8()) {
        action = D_00200C2C;
        D_00200B9C = 0;
        if (action != 4)
            goto resume_action;
        message_id = 0xa65;
        goto show_message;
    }
    if (!func_132E00()) {
        action = D_00200C2C;
        D_00200B9C = 0;
        if (action != 4)
            goto resume_action;
        message_id = 0xa65;
        goto show_message;
    }
    if (func_132EF8()) {
        action = D_00200C2C;
        D_00200B9C = 0;
        if (action != 4)
            goto resume_action;
        message_id = 0xa68;
show_message:
        message = func_1324B0(message_id);
        D_00200C28 = 0x1e;
        D_00200C24 = message;
        func_1356E0(menu, 6);
        return;
    }

    buttons = func_088020(0x6b10);
    if (buttons & 8) {
        if (D_00200BB0)
            goto alternate_action;
        func_1356E0(menu, 0x1f);
        return;
    }
    if (buttons & 0x1000) {
        if (D_00200BB0) {
alternate_action:
            D_00200C14 = 0x1d;
            func_1356E0(menu, 0x13);
        } else {
            func_1356E0(menu, 0x1e);
        }
        return;
    }
    if (buttons & 0x10) {
        func_0B6020(8);
        if (--D_00200B9C < 0)
            D_00200B9C = 3;
    } else if (buttons & 0x40) {
        func_0B6020(8);
        if (++D_00200B9C > 3)
            D_00200B9C = 0;
    } else {
        if (!(buttons & 0x4000))
            return;
        action = D_00200C2C;
        if (D_00200BB0)
            func_1356E0(menu, action);
        else
            func_1356C8(menu, action);
        return;
    }
    func_0B2BE0(D_00200BD8);
    return;

resume_action:
    if (D_00200BB0)
        func_1356E0(menu, action);
    else
        func_1356C8(menu, action);
}
