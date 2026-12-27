/* RAC5 role
 * Symbol: func_0A4250
 * Name: UpdateQuickSelectSlot
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Suppresses input during the slot delay, updates the active quick select page
 *   and fades in up to five elements. Clears the selection after 51 ticks in mode 2.
 * Evidence: UpdateQuickSelectInput consumes the adjusted coordinates. A new element
 *   appears every two ticks and intensity rises by 203 up to 255.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A4ED8
 */
typedef struct {
    int w0; char pad4[0x10]; int w14; char pad18[0x10]; unsigned char b28; char pad29[0x13];
    unsigned char b3C; char pad3D[3]; unsigned w40[5]; int w54; int w58; unsigned char b5C;
    char pad5D[3]; int w60; unsigned char b64; unsigned char b65; char pad66[2]; char *p68;
} Slot;
extern int D_001117EC;
extern Slot D_00111AA0[];
extern char D_00111960[];
extern unsigned char D_00111B80[];
extern void *func_016928(int *out);
extern void func_0A3D88(int x, int y);
extern void func_07F860(int a, int b, int c, int d, int e, int f);
extern void func_0A39C0(void);
extern void func_0A3C10(void);

void func_0A4250(int x, int y)
{
    int loc[4];
    Slot *e;
    int a2;
    int t;
    int i;
    int v;
    unsigned lim;
    unsigned top;

    e = &D_00111AA0[D_001117EC];
    if (e->w0 == 8) return;
    if (e->w58 == -1) return;
    if (e->b28) {
        e->b28 = e->b28 - 1;
        y = 0;
        x = 0;
    }
    func_016928(loc);
    if (loc[0] != 6) {
        a2 = 0;
        t = e->w54 > 0 ? e->w54 - 1 : 0;
        e->w54 = t;
        if (t != 0) a2 = e->w58;
        e->w58 = a2;
        e->p68 = D_00111960 + D_001117EC * 0xA0 + a2 * 0x28;
    }
    if (e->p68 == 0) return;
    func_0A3D88(x, y);
    if (D_00111B80[D_001117EC]) {
        func_07F860(D_001117EC + 1, 0xA0000000, 0x26, 0x26, 2, 0);
    }
    func_0A39C0();
    func_0A3C10();
    if (e->w0 == 4) return;
    if (e->b3C) {
        e->b3C = e->b3C - 1;
    } else if (e->b5C) {
        e->b65 = e->b65 - 1;
        if ((signed char)e->b65 <= 0) {
            e->b65 = 2;
            v = e->b64 + 1;
            e->b64 = v;
            lim = 5;
            if ((unsigned char)v > lim) e->b64 = lim;
        }
        for (i = 0; i < e->b64; i++) {
            top = 0xFF;
            e->w40[i] += 0xCB;
            if (e->w40[i] > top) e->w40[i] = top;
        }
    }
    if (e->w58 == 2) {
        e->w60 = e->w60 + 1;
        if (e->w60 >= 0x33) {
            e->w60 = 0;
            e->w14 = -1;
        }
    }
}
