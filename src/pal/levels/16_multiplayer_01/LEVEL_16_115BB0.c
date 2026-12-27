/* RAC5 role
 * Symbol: func_115BB0
 * Name: ShowMatchStatusCaption
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Sends both players the same caption for 75 frames and saves the supplied
 *   status. Uses text 0x1904 or 0x18B0 for fixed messages, otherwise inserts a name into
 *   0x18AF.
 * Evidence: func_115498 selects the name lookup. The loop calls func_0A7FD0 for indices
 *   zero and one with the same buffer.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x116DE8
 */
extern unsigned char D_001B8373;
extern unsigned char D_001B8371;
extern int D_001B8358;
extern int D_001B835C;
extern char D_002DFA30[];
extern char D_001CF8F0[];

extern char *func_10F330(int id);
extern unsigned char func_115498(void);
extern int func_1161E0(int v);
extern char *func_1165C8(void *v);
extern char *func_115350(int v);
extern char *strcpy(char *dst, const char *src);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_0A7FD0(int screen, char *text, int a, int b);

int func_115BB0(int value)
{
    char *name;
    int q;
    int i;

    if (D_001B8373) {
        strcpy(D_002DFA30, func_10F330(0x1904));
    } else if (D_001B8371 == 0) {
        if (func_115498() == 0) {
            q = func_1161E0(D_001B8358);
            name = q ? func_1165C8((void *)q) : 0;
            sprintf(D_002DFA30, func_10F330(0x18AF), name ? name : D_001CF8F0);
        } else {
            sprintf(D_002DFA30, func_10F330(0x18AF), func_115350(D_001B8358));
        }
    } else {
        strcpy(D_002DFA30, func_10F330(0x18B0));
    }
    for (i = 0; i < 2; i++) {
        func_0A7FD0(i, D_002DFA30, 0, 0x4B);
    }
    D_001B835C = value;
    return 1;
}
