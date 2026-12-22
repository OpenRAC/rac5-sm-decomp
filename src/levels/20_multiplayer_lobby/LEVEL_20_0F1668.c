/* RAC5 role
 * Symbol: func_0F1668
 * Name: UpdateProfileCreateMenu
 * Kind: inferred
 * Subsystem: Multiplayer / Profile menu
 * Confidence: medium
 * Behavior: Runs one step of the state held in D_00205344. State 0 either
 *   advances to state 1 or closes the menu. State 1 shows a message built from
 *   text 0x6E3 with one number and leaves the menu when the dialog is answered
 *   or the check func_0E2A40 passes. State 2 converts the entered
 *   wide-character name, shows a two-option question with it, and on the first
 *   option clears the chosen 0x5F8-byte profile and starts the entry dialog
 *   with func_0F1A68 as callback; both options return to state 0.
 * Evidence: The cleared record is the entry D_00205340 of the array at
 *   offset 4 of D_00104198; the accepted name check of the same level reads a
 *   name string at the start of these records. func_0B0B78 shows the dialog
 *   and func_0B0680 returns the answer. The exact texts are not in the
 *   executable.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F1668; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F1668 */
typedef struct Profile {
    char data[0x5F8];
} Profile;

typedef struct Card {
    int w00;
    Profile profiles[1];
} Card;

extern int D_00205344;
extern int D_00205340;
extern char D_002049E8[];
extern Card *D_00104198;

extern int sprintf(char *buf, const char *fmt, ...);
extern void *memset(void *p, int c, unsigned int n);
extern int func_089D50(unsigned short *src, unsigned char *dst, int srcn, unsigned int dstmax);
extern int func_08F6B0(int index);
extern int func_096438(int a0);
extern unsigned int func_0B0680(void);
extern unsigned int func_0B0690(void);
extern void func_0B0958(int a0);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a0);
extern char *func_0E2118(int key);
extern int func_0E2A40(int unused);
extern int func_0E3270(void);
extern void func_0EFFE0(void);
extern void func_0EFFF0(void *obj);
extern void func_0F0340(void *a0, void *a1, void *a2, int (*a3)(int, void *), int t0);
extern int func_0F1550(void);
extern int func_0F1590(void);
extern int func_0F1A68(int a0, void *a1);

void func_0F1668(void)
{
    switch (D_00205344) {
    case 1: {
        int need = func_0E3270();

        sprintf(D_002049E8, func_0E2118(0x6E3), need);
        func_0B0B78(2, D_002049E8, func_0E2118(0x218), 0);
        if (func_0E2A40(0) != 0) {
            func_0B0BB0(0xA);
        } else {
            if (func_0B0680() != 2) {
                break;
            }
            func_0B0958(0);
        }
        func_096438(0x27);
        break;
    }
    case 0:
        if (func_0F1550() == 0) {
            D_00205344 = 1;
        } else {
            func_0EFFF0((void *)0x27);
        }
        break;
    case 2: {
        unsigned char name[0x20];
        unsigned short wide[0x100];
        int answer;

        wide[0] = 0;
        func_089D50(wide, name, 0x200, 0x20);
        sprintf(D_002049E8, func_0E2118(0x9E3), name);
        func_0B0B78(3, D_002049E8, func_0E2118(0x216), func_0E2118(0x218));
        answer = func_0B0680();
        if (answer == 1) {
            int size = sizeof(Profile);

            if (func_0B0690() != 0) {
                func_0B0958(0);
            }
            func_08F6B0(1);
            func_08F6B0(6);
            memset((char *)D_00104198->profiles + D_00205340 * size, 0, size);
            func_0F1590();
            func_0F0340((void *)0xFF, (void *)0x101, (void *)0x100, func_0F1A68, 2);
            func_0EFFE0();
            D_00205344 = 0;
        } else if (answer == 2) {
            if (func_0B0690() != 0) {
                func_0B0958(0);
            }
            D_00205344 = 0;
        }
        break;
    }
    }
}
