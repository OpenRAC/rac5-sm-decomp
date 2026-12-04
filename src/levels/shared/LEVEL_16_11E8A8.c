/* Confirmation and selection update for menu 0x2C in the USA multiplayer modules.
 * The 372-byte callback links exactly at all five reviewed placements with
 * placement-local call and data bindings. Reopen in the complete module gate
 * with those bindings and keep the following alignment word out of the body.
 */

typedef struct {
    unsigned char unknown[0xD0];
    int next_screen;
} MenuItem;

/* The menu's index helper returns an entry as a 32-bit word. */
struct vec {
    int *base;
    int count;
    int index;
};

typedef struct {
    struct vec entries;
    unsigned char unknown_0c[8];
    unsigned int flags;
    unsigned char unknown_18[4];
    int color;
    unsigned char unknown_20[0x48];
    int scroll;
} Menu;

extern Menu D_001BAC50;
extern int D_002E163C;
extern char D_001AAAB0[];
extern unsigned int func_0795B8(int mask);
extern int func_0A1420(char *color);
extern int func_0A50B0(int sound);
extern int func_0A86F8(Menu *menu, int buttons);
extern int func_0A9458(struct vec *entries);
extern int func_0ABF08(int screen);
extern unsigned int func_0C6150(void);
extern unsigned int func_0C6160(void);
extern void func_0C6428(int mode);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern char *func_10F330(int text_id);

void func_11E8A8(void)
{
    unsigned int buttons;
    int confirmation = D_002E163C;
    unsigned int result;
    char *text;
    char *first;
    char *second;
    MenuItem *selected;
    int screen;

    if (confirmation != 0) {
        if (confirmation == 1) {
            text = func_10F330(0x777);
            first = func_10F330(0x216);
            second = func_10F330(0x218);
            func_0C6648(3, text, first, second);
            result = func_0C6150();
            if (result == confirmation) {
                if (func_0C6160())
                    func_0C6428(0);
                func_0ABF08(0x27);
            } else if (result == 2) {
                if (func_0C6160())
                    func_0C6428(0);
                D_002E163C = 0;
            }
        }
    } else {
        buttons = func_0795B8(0x6B10);
        if (buttons & 0x1000) {
            D_002E163C = 1;
            return;
        }
        if (buttons & 0x4000) {
            selected = (MenuItem *)func_0A9458(&D_001BAC50.entries);
            if (selected != 0) {
                screen = selected->next_screen;
                func_0A50B0(1);
                func_0A50B0(6);
                func_0ABF08(screen);
            }
        } else {
            func_0A86F8(&D_001BAC50, buttons);
        }
    }
    D_001BAC50.color = func_0A1420(D_001AAAB0);
}
