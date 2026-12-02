/* USA LEVEL_16.REL 0x11F568, 584 bytes.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link: 580/584 bytes, 45 differing words, first at +0x40.
 * Reopen when the record addressing and separate memset length setup are understood.
 */

typedef struct MenuItem MenuItem;
typedef int (*MenuItemCallback)(int, MenuItem *);

extern int D_002E1E04;
extern int D_002E1E00;
extern unsigned char *D_001A1AB8;
extern char D_002E1490[];

extern int func_11F450(void);
extern void func_11DEF0(int menu);
extern int func_110488(void);
extern char *func_10F330(int key);
extern void func_0C6648(int mode, char *message, char *accept, char *cancel);
extern int func_10FC58(int unused);
extern void func_0C6680(unsigned int duration);
extern unsigned int func_0C6150(void);
extern unsigned int func_0C6160(void);
extern void func_0C6428(int play_sound);
extern int func_0ABF08(int menu);
extern int func_09F658(unsigned short *src, unsigned char *dst,
                       int srcn, unsigned int dstmax);
extern int func_0A50B0(int index);
extern int func_11F490(void);
extern int func_11F968(int index, MenuItem *item);
extern void func_11E240(int a, int b, int c, MenuItemCallback callback, int count);
extern void func_11DEE0(void);
extern int sprintf(char *dst, const char *format, ...);
extern void *memset(void *dst, int value, unsigned int size);

void func_11F568(void)
{
    switch (D_002E1E04) {
    case 1: {
        int value = func_110488();

        sprintf(D_002E1490, func_10F330(0x6E3), value);
        func_0C6648(2, D_002E1490, func_10F330(0x218), 0);
        if (func_10FC58(0)) {
            func_0C6680(10);
        } else {
            if (func_0C6150() != 2) {
                break;
            }
            func_0C6428(0);
        }
        func_0ABF08(0x27);
        break;
    }
    case 0:
        if (func_11F450() == 0) {
            D_002E1E04 = 1;
        } else {
            func_11DEF0(0x27);
        }
        break;
    case 2: {
        unsigned char converted[32];
        unsigned short input[256];
        char *accept;
        char *cancel;
        unsigned int choice;

        input[0] = 0;
        func_09F658(input, converted, 512, sizeof(converted));
        sprintf(D_002E1490, func_10F330(0x9E3), (char *)converted);
        accept = func_10F330(0x216);
        cancel = func_10F330(0x218);
        func_0C6648(3, D_002E1490, accept, cancel);
        choice = func_0C6150();
        if (choice == 1) {
            if (func_0C6160()) {
                func_0C6428(0);
            }
            func_0A50B0(1);
            func_0A50B0(6);
            /* The clear starts four bytes inside the selected record. */
            memset(D_001A1AB8 + D_002E1E00 * 0x5F8 + 4, 0, 0x5F8);
            func_11F490();
            func_11E240(0xFF, 0x101, 0x100, func_11F968, 2);
            func_11DEE0();
            D_002E1E04 = 0;
        } else if (choice == 2) {
            if (func_0C6160()) {
                func_0C6428(0);
            }
            D_002E1E04 = 0;
        }
        break;
    }
    }
}
