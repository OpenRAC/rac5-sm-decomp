/*
 * Handles the settings page. Back closes the page immediately. Other
 * terminal actions refresh its displayed value after applying their change.
 *
 * 1032 of 1040 bytes with 199 different words at the level 16 link, first
 * at +0x30. Revisit the dialog and column wrap control flow, and reconcile
 * the menu lookup and lock-mask declarations with their other callers.
 */
typedef struct {
    char content[0xd0];
    int command;
} SettingsOption;

typedef struct {
    char leading[0x1c];
    int display_result;
} SettingsPage;

typedef struct {
    char leading[0x0c];
    unsigned int first_value;
    char reserved[4];
    unsigned int second_value;
    unsigned int third_value;
    unsigned int option_mask;
} SettingsValues;

extern int D_002E2A44;
extern SettingsPage D_001BCEA0;
extern unsigned int D_001BCF48;
extern SettingsValues D_001BC090;
extern char D_001AAAB0[];

extern unsigned int func_0795B8(int value);
extern char *func_10F330(int id);
extern void func_0C6648(int, void *, void *, void *);
extern unsigned int func_0C6150(void);
extern SettingsOption *func_0A9458(void *page);
extern int func_0A50B0(int index);
extern int func_0ABF08(int mode);
extern int func_121BB8(SettingsValues *values);
extern int func_0A86F8(SettingsPage *page, int input);
extern int func_0A1420(void *page);

void func_123C80(void)
{
    unsigned int input = func_0795B8(0x6b10);
    SettingsOption *selected;
    unsigned int cursor;
    int command;

    if (D_002E2A44 != 0) {
        if (D_002E2A44 == 1) {
            char *message = func_10F330(0x9e6);
            char *button = func_10F330(0x218);

            func_0C6648(2, message, button, 0);
            if (func_0C6150() == 2)
                D_002E2A44 = 0;
        }
        goto refresh;
    }

    selected = func_0A9458(&D_001BCEA0);
    if (input & 0x1000) {
        func_0A50B0(0);
        func_0A50B0(7);
        func_0ABF08(0x2d);
        return;
    }
    if (input & 0x8000) {
        func_0ABF08(0x32);
        goto refresh;
    }

    if (input & 0x20) {
        if (!selected)
            goto refresh;

        command = selected->command;
        switch (command) {
        case 0:
            func_0A50B0(0xb);
            D_001BC090.first_value = D_001BC090.first_value == 6
                                    ? 0 : D_001BC090.first_value + 1;
            break;
        case 1:
            func_0A50B0(0xb);
            D_001BC090.second_value = D_001BC090.second_value == 99
                                     ? 0 : D_001BC090.second_value + 1;
            break;
        case 2:
            func_0A50B0(0xb);
            D_001BC090.third_value = D_001BC090.third_value == 99
                                    ? 0 : D_001BC090.third_value + 1;
            break;
        case 3:
            func_0A50B0(0xb);
            cursor = D_001BCF48;
            if (cursor == 3)
                D_001BCF48 = 0;
            else if (cursor == 7)
                D_001BCF48 = 4;
            else
                D_001BCF48 = cursor + 1;
            break;
        }
    } else if (input & 0x80) {
        if (!selected)
            goto refresh;

        command = selected->command;
        switch (command) {
        case 0:
            func_0A50B0(0xb);
            D_001BC090.first_value = D_001BC090.first_value == 0
                                    ? 6 : D_001BC090.first_value - 1;
            break;
        case 1:
            func_0A50B0(0xb);
            D_001BC090.second_value = D_001BC090.second_value == 0
                                     ? 99 : D_001BC090.second_value - 1;
            break;
        case 2:
            func_0A50B0(0xb);
            D_001BC090.third_value = D_001BC090.third_value == 0
                                    ? 99 : D_001BC090.third_value - 1;
            break;
        case 3:
            func_0A50B0(0xb);
            cursor = D_001BCF48;
            if (cursor == 0)
                D_001BCF48 = 3;
            else if (cursor == 4)
                D_001BCF48 = 7;
            else
                D_001BCF48 = cursor - 1;
            break;
        }
    } else if (selected && selected->command == 3) {
        if (input & 0x4000) {
            unsigned int locked = func_121BB8(&D_001BC090);

            if ((locked >> (D_001BCF48 & 31)) & 1) {
                func_0A50B0(0xb);
            } else {
                func_0A50B0(1);
                D_001BC090.option_mask ^= 1u << (D_001BCF48 & 31);
            }
        } else if ((input & 0x10) && D_001BCF48 >= 4) {
            func_0A50B0(0xb);
            D_001BCF48 -= 4;
        } else if ((input & 0x40) && D_001BCF48 < 4) {
            func_0A50B0(0xb);
            D_001BCF48 += 4;
        } else {
            func_0A86F8(&D_001BCEA0, input);
        }
    } else {
        func_0A86F8(&D_001BCEA0, input);
    }

refresh:
    D_001BCEA0.display_result = func_0A1420(D_001AAAB0);
}
