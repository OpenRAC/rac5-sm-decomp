/* RAC5 role
 * Symbol: func_11F568
 * Name: UpdateProfileCreateMenu
 * Kind: inferred
 * Subsystem: Multiplayer / Profile menu
 * Confidence: medium
 * Behavior: Runs one step of the state held in D_002E1E04. State 0 either
 *   advances to state 1 or closes the menu. State 1 shows a message built from
 *   text 0x6E3 with one number and leaves the menu when the dialog is answered
 *   or the check func_10FC58 passes. State 2 converts the entered
 *   wide-character name, shows a two-option question with it, and on the first
 *   option clears the chosen 0x5F8-byte profile and starts the entry dialog
 *   with func_11F968 as callback; both options return to state 0.
 * Evidence: The cleared record is the entry D_002E1E00 of the array at
 *   offset 4 of D_001A1AB8; the accepted name check of the same level reads a
 *   name string at the start of these records. func_0C6648 shows the dialog
 *   and func_0C6150 returns the answer. The exact texts are not in the
 *   executable.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x11F568; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x11F568 */
typedef struct Profile {
    char data[0x5F8];
} Profile;

typedef struct Card {
    int w00;
    Profile profiles[1];
} Card;

extern int D_002E1E04;
extern int D_002E1E00;
extern char D_002E1490[];
extern Card *D_001A1AB8;

extern int sprintf(char *buf, const char *fmt, ...);
extern void *memset(void *p, int c, unsigned int n);
extern int func_09F658(unsigned short *src, unsigned char *dst, int srcn, unsigned int dstmax);
extern int func_0A50B0(int index);
extern int func_0ABF08(int a0);
extern unsigned int func_0C6150(void);
extern unsigned int func_0C6160(void);
extern void func_0C6428(int a0);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a0);
extern char *func_10F330(int key);
extern int func_10FC58(int unused);
extern int func_110488(void);
extern void func_11DEE0(void);
extern void func_11DEF0(void *obj);
extern void func_11E240(void *a0, void *a1, void *a2, int (*a3)(int, void *), int t0);
extern int func_11F450(void);
extern int func_11F490(void);
extern int func_11F968(int a0, void *a1);

void func_11F568(void)
{
    switch (D_002E1E04) {
    case 1: {
        int need = func_110488();

        sprintf(D_002E1490, func_10F330(0x6E3), need);
        func_0C6648(2, D_002E1490, func_10F330(0x218), 0);
        if (func_10FC58(0) != 0) {
            func_0C6680(0xA);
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
            func_11DEF0((void *)0x27);
        }
        break;
    case 2: {
        unsigned char name[0x20];
        unsigned short wide[0x100];
        int answer;

        wide[0] = 0;
        func_09F658(wide, name, 0x200, 0x20);
        sprintf(D_002E1490, func_10F330(0x9E3), name);
        func_0C6648(3, D_002E1490, func_10F330(0x216), func_10F330(0x218));
        answer = func_0C6150();
        if (answer == 1) {
            int size = sizeof(Profile);

            if (func_0C6160() != 0) {
                func_0C6428(0);
            }
            func_0A50B0(1);
            func_0A50B0(6);
            memset((char *)D_001A1AB8->profiles + D_002E1E00 * size, 0, size);
            func_11F490();
            func_11E240((void *)0xFF, (void *)0x101, (void *)0x100, func_11F968, 2);
            func_11DEE0();
            D_002E1E04 = 0;
        } else if (answer == 2) {
            if (func_0C6160() != 0) {
                func_0C6428(0);
            }
            D_002E1E04 = 0;
        }
        break;
    }
    }
}
