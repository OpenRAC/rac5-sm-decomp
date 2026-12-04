/* USA LEVEL_01.REL:0x0C9680. Retained C hypothesis.
 * GNU EE (pinned, gnu-ee-trial) links 1020 bytes against 1016.
 * First differing word at +0x0 in the linked body.
 * Reopen with the placement of the early input gate and complete block layout
 * around the music-volume call.
 */
struct MenuItem {
    char pad00[0xcc];
    unsigned char enabled;
    char padcd[3];
    int action;
};

struct Obj {
    struct MenuItem **items;
    int item_count;
    int selected;
    char pad0c[8];
    int f14;
    char pad18[4];
    int result;
    char pad20[0x48];
    int f68;
};

extern struct Obj D_00201190;
extern int D_00200CE0, D_00200CE4, D_00200CE8;
extern unsigned int D_00201238, D_0020123C;
extern char D_001EF41C, D_00200CDC, D_00200CED;
extern char D_001FCA30[];

extern unsigned int func_0D7920(void);
extern int func_132DE0(int);
extern unsigned int func_027408(int, int);
extern int func_0B99C8(char *, unsigned int, int, int);
extern int func_132E40(void);
extern unsigned int func_088020(int);
extern unsigned int func_0D6A68(void);
extern unsigned int func_0D73D8(void);
extern unsigned int func_0D6A58(void);
extern void func_0D6D30(int);
extern unsigned int func_133118(void);
extern void func_0C9620(void);
extern void func_0C95A0(void);
extern void func_025498(void);
extern void SND_SetGlobalMusicVolume__Ff(float);
extern void func_0C9308(int (*)(void), void (*)(void));
extern int func_0C9428(void);
extern void func_0C94A8(void);
extern int func_0BCA80(int);
extern void func_0C94D8(void);
extern void func_01A828(int, int);
extern int func_0B6020(int);
extern void func_0C6BB8(void);
extern void func_0C6C30(void);
extern void func_0CB340(unsigned int);
extern void func_02A0B0(void);
extern int func_0B96A8(struct Obj *, int);
extern int func_0B2AB8(char *);

void func_0C9680(void)
{
    struct MenuItem *item;
    unsigned int buttons;
    unsigned int state;
    unsigned char pending = 0;
    int action;

    if (func_0D7920())
        return;

    if (func_132DE0(0)) {
        if (func_027408(0x92, 0xff) == 0)
            func_0B99C8((char *)&D_00201190, 0, 1, 1);
        else
            func_0B99C8((char *)&D_00201190, 0, 0, 1);

        if (func_132E40())
            func_0B99C8((char *)&D_00201190, 1, 1, 1);
        else
            func_0B99C8((char *)&D_00201190, 1, 0, 1);
    } else {
        func_0B99C8((char *)&D_00201190, 0, 0, 1);
        func_0B99C8((char *)&D_00201190, 1, 0, 1);
    }
    buttons = func_088020(0x6b10);
    if (func_0D6A68() && func_0D73D8())
        pending = D_00200CE0 != 1;

    if (pending) {
        state = func_0D6A58();
        if (state == 1) {
            if (D_00200CE4 == 1) {
                D_00200CE4 = 2;
                func_0D6D30(0);
                func_0C9620();
            } else if (D_00200CE0 == 2) {
                func_0D6D30(0);
                func_0C95A0();
            } else {
                func_025498();
                func_0D6D30(0);
                D_001EF41C = 0;
                SND_SetGlobalMusicVolume__Ff(0.0f);
                D_00200CDC = 1;
                func_0C9308(func_0C9428, func_0C94A8);
                func_0BCA80(0x26);
            }
        } else if (state == 2) {
            func_0D6D30(0);
            if (D_00200CE0 == 2)
                D_00200CE0 = 4;
            if (D_00200CE4 == 1) {
                D_00201238 = func_133118();
                D_00200CE0 = 4;
                D_00200CE4 = 0;
            }
            if (D_00200CE8 == 1)
                D_00200CE8 = 0;
        } else {
            func_0C94D8();
        }
        return;
    }

    if (buttons & 8) {
        func_0B6020(7);
        func_01A828(4, 0);
    } else if (buttons & 0x1000) {
        func_0B6020(0);
        func_0B6020(7);
        if (D_0020123C != 0) {
            func_0BCA80(D_0020123C);
            D_0020123C = 0;
        } else {
            func_0BCA80(3);
        }
    } else if (buttons & 0x4000) {
        item = D_00201190.items[D_00201190.selected];
        if (item->enabled) {
            action = item->action;
            switch (action) {
            case 1000:
                func_0C6BB8();
                break;
            case 1001:
                func_0C6C30();
                break;
            case 1002:
            case 1003:
                func_0C94D8();
                break;
            case 0:
                func_01A828(4, 0);
                break;
            default:
                func_0B6020(6);
                if (action == 10)
                    func_0CB340(6);
                func_0BCA80(action);
                break;
            }
            func_0B6020(1);
        }
    } else {
        if (D_00200CED && D_00200CE4 == 0) {
            func_02A0B0();
            D_00200CED = 0;
        }
        func_0B96A8(&D_00201190, buttons);
    }
    D_00201190.result = func_0B2AB8(D_001FCA30);
}
