/* RAC5 role
 * Symbol: func_0E84B0
 * Name: ShowMatchStatusCaption
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Sends both players the same caption for 75 frames and saves the supplied
 *   status. Uses text 0x1904 or 0x18B0 for fixed messages, otherwise inserts a name into
 *   0x18AF.
 * Evidence: func_0E7DE0 selects the name lookup. The loop calls func_092500 for indices
 *   zero and one with the same buffer.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0E9688
 */
extern unsigned char D_0011AA13;
extern unsigned char D_0011AA11;
extern int D_0011A9F8;
extern int D_0011A9FC;
extern char D_00202F88[];
extern char D_00130960[];

extern char *func_0E2118(int id);
extern unsigned char func_0E7DE0(void);
extern int func_0E8AE0(int v);
extern char *func_0E8EC8(void *v);
extern char *func_0E7CC0(int v);
extern char *strcpy(char *dst, const char *src);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_092500(int screen, char *text, int a, int b);

int func_0E84B0(int value)
{
    char *name;
    int q;
    int i;

    if (D_0011AA13) {
        strcpy(D_00202F88, func_0E2118(0x1904));
    } else if (D_0011AA11 == 0) {
        if (func_0E7DE0() == 0) {
            q = func_0E8AE0(D_0011A9F8);
            name = q ? func_0E8EC8((void *)q) : 0;
            sprintf(D_00202F88, func_0E2118(0x18AF), name ? name : D_00130960);
        } else {
            sprintf(D_00202F88, func_0E2118(0x18AF), func_0E7CC0(D_0011A9F8));
        }
    } else {
        strcpy(D_00202F88, func_0E2118(0x18B0));
    }
    for (i = 0; i < 2; i++) {
        func_092500(i, D_00202F88, 0, 0x4B);
    }
    D_0011A9FC = value;
    return 1;
}
