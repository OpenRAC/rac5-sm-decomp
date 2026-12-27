/* RAC5 role
 * Symbol: func_114958
 * Name: ShowMatchStatusCaption
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Sends both players the same caption for 75 frames and saves the supplied
 *   status. Uses text 0x1904 or 0x18B0 for fixed messages, otherwise inserts a name into
 *   0x18AF.
 * Evidence: func_114240 selects the name lookup. The loop calls func_0A6FA8 for indices
 *   zero and one with the same buffer.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x115B90
 */
extern unsigned char D_001B97F3;
extern unsigned char D_001B97F1;
extern int D_001B97D8;
extern int D_001B97DC;
extern char D_002DFDB0[];
extern char D_001D0E70[];

extern char *func_10DFE0(int id);
extern unsigned char func_114240(void);
extern int func_114F88(int v);
extern char *func_115370(void *v);
extern char *func_1140F0(int v);
extern char *strcpy(char *dst, const char *src);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_0A6FA8(int screen, char *text, int a, int b);

int func_114958(int value)
{
    char *name;
    int q;
    int i;

    if (D_001B97F3) {
        strcpy(D_002DFDB0, func_10DFE0(0x1904));
    } else if (D_001B97F1 == 0) {
        if (func_114240() == 0) {
            q = func_114F88(D_001B97D8);
            name = q ? func_115370((void *)q) : 0;
            sprintf(D_002DFDB0, func_10DFE0(0x18AF), name ? name : D_001D0E70);
        } else {
            sprintf(D_002DFDB0, func_10DFE0(0x18AF), func_1140F0(D_001B97D8));
        }
    } else {
        strcpy(D_002DFDB0, func_10DFE0(0x18B0));
    }
    for (i = 0; i < 2; i++) {
        func_0A6FA8(i, D_002DFDB0, 0, 0x4B);
    }
    D_001B97DC = value;
    return 1;
}
