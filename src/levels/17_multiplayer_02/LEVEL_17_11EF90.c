/* RAC5 role
 * Symbol: func_11EF90
 * Name: UpdateProfileCreateMenu
 * Kind: inferred
 * Subsystem: Multiplayer / Profile menu
 * Confidence: medium
 * Behavior: Runs one step of the state held in D_002D3104. State 0 either
 *   advances to state 1 or closes the menu. State 1 shows a message built from
 *   text 0x6E3 with one number and leaves the menu when the dialog is answered
 *   or the check func_10F1D0 passes. State 2 converts the entered
 *   wide-character name, shows a two-option question with it, and on the first
 *   option clears the chosen 0x5F8-byte profile and starts the entry dialog
 *   with func_11F390 as callback; both options return to state 0.
 * Evidence: The cleared record is the entry D_002D3100 of the array at
 *   offset 4 of D_001950B8; the accepted name check of the same level reads a
 *   name string at the start of these records. func_0C5B88 shows the dialog
 *   and func_0C5690 returns the answer. The exact texts are not in the
 *   executable.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x11EF90; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x11EF90 */
typedef struct Profile {
    char data[0x5F8];
} Profile;

typedef struct Card {
    int w00;
    Profile profiles[1];
} Card;

extern int D_002D3104;
extern int D_002D3100;
extern char D_002D2790[];
extern Card *D_001950B8;

extern int sprintf(char *buf, const char *fmt, ...);
extern void *memset(void *p, int c, unsigned int n);
extern int func_09EB50(unsigned short *src, unsigned char *dst, int srcn, unsigned int dstmax);
extern int func_0A4590(int index);
extern int func_0AB448(int a0);
extern unsigned int func_0C5690(void);
extern unsigned int func_0C56A0(void);
extern void func_0C5968(int a0);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a0);
extern char *func_10E8A8(int key);
extern int func_10F1D0(int unused);
extern int func_10FA00(void);
extern void func_11D908(void);
extern void func_11D918(void *obj);
extern void func_11DC68(void *a0, void *a1, void *a2, int (*a3)(int, void *), int t0);
extern int func_11EE78(void);
extern int func_11EEB8(void);
extern int func_11F390(int a0, void *a1);

void func_11EF90(void)
{
    switch (D_002D3104) {
    case 1: {
        int need = func_10FA00();

        sprintf(D_002D2790, func_10E8A8(0x6E3), need);
        func_0C5B88(2, D_002D2790, func_10E8A8(0x218), 0);
        if (func_10F1D0(0) != 0) {
            func_0C5BC0(0xA);
        } else {
            if (func_0C5690() != 2) {
                break;
            }
            func_0C5968(0);
        }
        func_0AB448(0x27);
        break;
    }
    case 0:
        if (func_11EE78() == 0) {
            D_002D3104 = 1;
        } else {
            func_11D918((void *)0x27);
        }
        break;
    case 2: {
        unsigned char name[0x20];
        unsigned short wide[0x100];
        int answer;

        wide[0] = 0;
        func_09EB50(wide, name, 0x200, 0x20);
        sprintf(D_002D2790, func_10E8A8(0x9E3), name);
        func_0C5B88(3, D_002D2790, func_10E8A8(0x216), func_10E8A8(0x218));
        answer = func_0C5690();
        if (answer == 1) {
            int size = sizeof(Profile);

            if (func_0C56A0() != 0) {
                func_0C5968(0);
            }
            func_0A4590(1);
            func_0A4590(6);
            memset((char *)D_001950B8->profiles + D_002D3100 * size, 0, size);
            func_11EEB8();
            func_11DC68((void *)0xFF, (void *)0x101, (void *)0x100, func_11F390, 2);
            func_11D908();
            D_002D3104 = 0;
        } else if (answer == 2) {
            if (func_0C56A0() != 0) {
                func_0C5968(0);
            }
            D_002D3104 = 0;
        }
        break;
    }
    }
}
