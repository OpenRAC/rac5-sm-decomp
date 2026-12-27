/* RAC5 role
 * Symbol: func_115310
 * Name: ShowMatchStatusCaption
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Sends both players the same caption for 75 frames and saves the supplied
 *   status. Uses text 0x1904 or 0x18B0 for fixed messages, otherwise inserts a name into
 *   0x18AF.
 * Evidence: func_114BF8 selects the name lookup. The loop calls func_0A7510 for indices
 *   zero and one with the same buffer.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x116548
 */
extern unsigned char D_001AB96B;
extern unsigned char D_001AB969;
extern int D_001AB950;
extern int D_001AB954;
extern char D_002D0D30[];
extern char D_001C2D70[];

extern char *func_10E8A8(int id);
extern unsigned char func_114BF8(void);
extern int func_115940(int v);
extern char *func_115D28(void *v);
extern char *func_114AB0(int v);
extern char *strcpy(char *dst, const char *src);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_0A7510(int screen, char *text, int a, int b);

int func_115310(int value)
{
    char *name;
    int q;
    int i;

    if (D_001AB96B) {
        strcpy(D_002D0D30, func_10E8A8(0x1904));
    } else if (D_001AB969 == 0) {
        if (func_114BF8() == 0) {
            q = func_115940(D_001AB950);
            name = q ? func_115D28((void *)q) : 0;
            sprintf(D_002D0D30, func_10E8A8(0x18AF), name ? name : D_001C2D70);
        } else {
            sprintf(D_002D0D30, func_10E8A8(0x18AF), func_114AB0(D_001AB950));
        }
    } else {
        strcpy(D_002D0D30, func_10E8A8(0x18B0));
    }
    for (i = 0; i < 2; i++) {
        func_0A7510(i, D_002D0D30, 0, 0x4B);
    }
    D_001AB954 = value;
    return 1;
}
