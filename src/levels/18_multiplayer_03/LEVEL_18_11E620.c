/* RAC5 role
 * Symbol: func_11E620
 * Name: UpdateProfileCreateMenu
 * Kind: inferred
 * Subsystem: Multiplayer / Profile menu
 * Confidence: medium
 * Behavior: Runs one step of the state held in D_002E2184. State 0 either
 *   advances to state 1 or closes the menu. State 1 shows a message built from
 *   text 0x6E3 with one number and leaves the menu when the dialog is answered
 *   or the check func_10E908 passes. State 2 converts the entered
 *   wide-character name, shows a two-option question with it, and on the first
 *   option clears the chosen 0x5F8-byte profile and starts the entry dialog
 *   with func_11EA20 as callback; both options return to state 0.
 * Evidence: The cleared record is the entry D_002E2180 of the array at
 *   offset 4 of D_001A2F38; the accepted name check of the same level reads a
 *   name string at the start of these records. func_0C5620 shows the dialog
 *   and func_0C5128 returns the answer. The exact texts are not in the
 *   executable.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x11E620; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x11E620 */
typedef struct Profile {
    char data[0x5F8];
} Profile;

typedef struct Card {
    int w00;
    Profile profiles[1];
} Card;

extern int D_002E2184;
extern int D_002E2180;
extern char D_002E1810[];
extern Card *D_001A2F38;

extern int sprintf(char *buf, const char *fmt, ...);
extern void *memset(void *p, int c, unsigned int n);
extern int func_09E668(unsigned short *src, unsigned char *dst, int srcn, unsigned int dstmax);
extern int func_0A40A8(int index);
extern int func_0AAEE0(int a0);
extern unsigned int func_0C5128(void);
extern unsigned int func_0C5138(void);
extern void func_0C5400(int a0);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a0);
extern char *func_10DFE0(int key);
extern int func_10E908(int unused);
extern int func_10F138(void);
extern void func_11CF98(void);
extern void func_11CFA8(void *obj);
extern void func_11D2F8(void *a0, void *a1, void *a2, int (*a3)(int, void *), int t0);
extern int func_11E508(void);
extern int func_11E548(void);
extern int func_11EA20(int a0, void *a1);

void func_11E620(void)
{
    switch (D_002E2184) {
    case 1: {
        int need = func_10F138();

        sprintf(D_002E1810, func_10DFE0(0x6E3), need);
        func_0C5620(2, D_002E1810, func_10DFE0(0x218), 0);
        if (func_10E908(0) != 0) {
            func_0C5658(0xA);
        } else {
            if (func_0C5128() != 2) {
                break;
            }
            func_0C5400(0);
        }
        func_0AAEE0(0x27);
        break;
    }
    case 0:
        if (func_11E508() == 0) {
            D_002E2184 = 1;
        } else {
            func_11CFA8((void *)0x27);
        }
        break;
    case 2: {
        unsigned char name[0x20];
        unsigned short wide[0x100];
        int answer;

        wide[0] = 0;
        func_09E668(wide, name, 0x200, 0x20);
        sprintf(D_002E1810, func_10DFE0(0x9E3), name);
        func_0C5620(3, D_002E1810, func_10DFE0(0x216), func_10DFE0(0x218));
        answer = func_0C5128();
        if (answer == 1) {
            int size = sizeof(Profile);

            if (func_0C5138() != 0) {
                func_0C5400(0);
            }
            func_0A40A8(1);
            func_0A40A8(6);
            memset((char *)D_001A2F38->profiles + D_002E2180 * size, 0, size);
            func_11E548();
            func_11D2F8((void *)0xFF, (void *)0x101, (void *)0x100, func_11EA20, 2);
            func_11CF98();
            D_002E2184 = 0;
        } else if (answer == 2) {
            if (func_0C5138() != 0) {
                func_0C5400(0);
            }
            D_002E2184 = 0;
        }
        break;
    }
    }
}
