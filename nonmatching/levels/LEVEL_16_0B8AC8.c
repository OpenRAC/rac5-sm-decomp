/*
 * Handles the multiplayer menu action and updates the selection state.
 *
 * 832 of 848 bytes with 187 different words at the level 16 link. The
 * first difference is at +0x1c and the named music call moves from
 * +0x160 to +0x154. Recover the status-test and action-branch scheduling
 * before reviewing the relocated helpers and menu records at other sites.
 */
typedef struct {
    unsigned char content[0xcc];
    unsigned char enabled;
    unsigned char flags[3];
    int command;
} MenuOption;

typedef struct {
    MenuOption **items;
    int count;
    int index;
    unsigned char state[0x10];
    int update_result;
} MenuSelection;

extern unsigned int func_0C7018(void);
extern unsigned int func_0AC020(void);
extern unsigned int func_079600(int, int);
extern unsigned int func_0C6160(void);
extern unsigned int func_0C6AD0(void);
extern unsigned int func_0C6150(void);
extern void func_0C6428(int);
extern unsigned int func_10FDD0(void);
extern void func_0B8A68(void);
extern void func_0B89E8(void);
extern void func_023080(void);
extern void SND_SetGlobalMusicVolume__Ff(float);
extern void func_0B8750(void (*)(void), void (*)(void));
extern void func_0B8870(void);
extern void func_0B88F0(void);
extern int func_0ABF08(int);
extern void func_0B8920(void);
extern int func_0A50B0(int);
extern void func_018B98(int, int);
extern void func_0B5828(void);
extern void func_0B58A0(void);
extern void func_0BAA40(unsigned int);
extern void func_027B08(void);
extern int func_0A86F8(MenuSelection *, int);
extern int func_0A1420(void *);

extern int D_001AED60;
extern int D_001AED64;
extern int D_001AED68;
extern int D_001AF0E0;
extern unsigned int D_001AF0E4;
extern unsigned char D_0019AEA4;
extern unsigned char D_001AED5C;
extern unsigned char D_001AED6D;
extern MenuSelection D_001AF038;
extern unsigned char D_001AAAB0[];

void func_0B8AC8(void)
{
    unsigned int input;
    unsigned char has_action;

    if (func_0C7018())
        return;

    has_action = 0;
    input = func_079600(0x6b10, func_0AC020());
    if (func_0C6160() && func_0C6AD0())
        has_action = D_001AED60 != 1;

    if (has_action) {
        unsigned int action = func_0C6150();

        if (action == 2) {
            func_0C6428(0);
            if (D_001AED60 == 2)
                D_001AED60 = 4;
            if (D_001AED64 == 1) {
                D_001AF0E0 = func_10FDD0();
                D_001AED60 = 4;
                D_001AED64 = 0;
            }
            if (D_001AED68 == 1)
                D_001AED68 = 0;
        } else if (action == 1) {
            if (D_001AED64 == 1) {
                D_001AED64 = 2;
                func_0C6428(0);
                func_0B8A68();
            } else if (D_001AED60 == 2) {
                func_0C6428(0);
                func_0B89E8();
            } else {
                func_023080();
                func_0C6428(0);
                D_0019AEA4 = 0;
                SND_SetGlobalMusicVolume__Ff(0.0f);
                D_001AED5C = (unsigned char)action;
                func_0B8750(func_0B8870, func_0B88F0);
                func_0ABF08(0x26);
            }
        } else {
            func_0B8920();
        }
        return;
    }

    if (input & 8) {
        func_0A50B0(7);
        func_018B98(4, 0);
    } else if (input & 0x1000) {
        unsigned int next;

        func_0A50B0(0);
        func_0A50B0(7);
        next = D_001AF0E4;
        if (next) {
            func_0ABF08(next);
            D_001AF0E4 = 0;
        } else {
            func_0ABF08(3);
        }
    } else if (input & 0x4000) {
        MenuOption *option = D_001AF038.items[D_001AF038.index];
        int command;

        if (!option->enabled)
            goto update_result;

        command = option->command;
        if (command == 1000) {
            func_0B5828();
        } else if (command == 1001) {
            func_0B58A0();
        } else if (command == 1002 || command == 1003) {
            func_0B8920();
        } else if (command == 0) {
            func_018B98(4, 0);
        } else {
            func_0A50B0(6);
            if (command == 10)
                func_0BAA40(6);
            func_0ABF08(command);
        }
        func_0A50B0(1);
    } else {
        if (D_001AED6D != 0 && D_001AED64 == 0) {
            func_027B08();
            D_001AED6D = 0;
        }
        func_0A86F8(&D_001AF038, input);
    }

update_result:
    D_001AF038.update_result = func_0A1420(D_001AAAB0);
}
