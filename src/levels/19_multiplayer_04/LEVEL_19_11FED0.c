/* RAC5 role
 * Symbol: func_11FED0
 * Name: UpdateProfileCreateMenu
 * Kind: inferred
 * Subsystem: Multiplayer / Profile menu
 * Confidence: medium
 * Behavior: Runs one step of the state held in D_002E1F84. State 0 either
 *   advances to state 1 or closes the menu. State 1 shows a message built from
 *   text 0x6E3 with one number and leaves the menu when the dialog is answered
 *   or the check func_1102F8 passes. State 2 converts the entered
 *   wide-character name, shows a two-option question with it, and on the first
 *   option clears the chosen 0x5F8-byte profile and starts the entry dialog
 *   with func_1202D0 as callback; both options return to state 0.
 * Evidence: The cleared record is the entry D_002E1F80 of the array at
 *   offset 4 of D_001A2C38; the accepted name check of the same level reads a
 *   name string at the start of these records. func_0C5F20 shows the dialog
 *   and func_0C5A28 returns the answer. The exact texts are not in the
 *   executable.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x11FED0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x11FED0 */
typedef struct Profile {
    char data[0x5F8];
} Profile;

typedef struct Card {
    int w00;
    Profile profiles[1];
} Card;

extern int D_002E1F84;
extern int D_002E1F80;
extern char D_002E1610[];
extern Card *D_001A2C38;

extern int sprintf(char *buf, const char *fmt, ...);
extern void *memset(void *p, int c, unsigned int n);
extern int func_09EEE8(unsigned short *src, unsigned char *dst, int srcn, unsigned int dstmax);
extern int func_0A4928(int index);
extern int func_0AB7E0(int a0);
extern unsigned int func_0C5A28(void);
extern unsigned int func_0C5A38(void);
extern void func_0C5D00(int a0);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a0);
extern char *func_10F9D0(int key);
extern int func_1102F8(int unused);
extern int func_110B28(void);
extern void func_11E848(void);
extern void func_11E858(void *obj);
extern void func_11EBA8(void *a0, void *a1, void *a2, int (*a3)(int, void *), int t0);
extern int func_11FDB8(void);
extern int func_11FDF8(void);
extern int func_1202D0(int a0, void *a1);

void func_11FED0(void)
{
    switch (D_002E1F84) {
    case 1: {
        int need = func_110B28();

        sprintf(D_002E1610, func_10F9D0(0x6E3), need);
        func_0C5F20(2, D_002E1610, func_10F9D0(0x218), 0);
        if (func_1102F8(0) != 0) {
            func_0C5F58(0xA);
        } else {
            if (func_0C5A28() != 2) {
                break;
            }
            func_0C5D00(0);
        }
        func_0AB7E0(0x27);
        break;
    }
    case 0:
        if (func_11FDB8() == 0) {
            D_002E1F84 = 1;
        } else {
            func_11E858((void *)0x27);
        }
        break;
    case 2: {
        unsigned char name[0x20];
        unsigned short wide[0x100];
        int answer;

        wide[0] = 0;
        func_09EEE8(wide, name, 0x200, 0x20);
        sprintf(D_002E1610, func_10F9D0(0x9E3), name);
        func_0C5F20(3, D_002E1610, func_10F9D0(0x216), func_10F9D0(0x218));
        answer = func_0C5A28();
        if (answer == 1) {
            int size = sizeof(Profile);

            if (func_0C5A38() != 0) {
                func_0C5D00(0);
            }
            func_0A4928(1);
            func_0A4928(6);
            memset((char *)D_001A2C38->profiles + D_002E1F80 * size, 0, size);
            func_11FDF8();
            func_11EBA8((void *)0xFF, (void *)0x101, (void *)0x100, func_1202D0, 2);
            func_11E848();
            D_002E1F84 = 0;
        } else if (answer == 2) {
            if (func_0C5A38() != 0) {
                func_0C5D00(0);
            }
            D_002E1F84 = 0;
        }
        break;
    }
    }
}
