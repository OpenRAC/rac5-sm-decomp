/* RAC5 role
 * Symbol: func_0D10A0
 * Name: UpdateQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Suppresses input during the delay, expires the temporary selection and
 *   updates the active slot. Fades in up to five elements in steps of 203 and clears a
 *   selection in mode two after 51 ticks.
 * Evidence: func_0D0C40 handles quick select input. The fade loop caps each level at
 *   255 before the mode two timer test.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0D1E28
 */
typedef struct Rec {
    int w0;
    char pad4[0x10];
    int w14;
    char pad18[0x10];
    unsigned char b28;
    char pad29[0x13];
    unsigned char b3C;
    char pad3D[3];
    unsigned int lv[4];
    unsigned int lv4;
    int w54;
    int w58;
    unsigned char b5C;
    char pad5D[3];
    int w60;
    unsigned char b64;
    unsigned char b65;
    char pad66[2];
    void *w68;
} Rec;
typedef struct Snap { int w0; int w4; int w8; int wC; } Snap;

extern int D_00216224;
extern Rec D_002164D8[];
extern char D_00216398[];
extern unsigned char D_002165B0[];

extern void *func_01B160(Snap *s);
extern void func_0D0C40(int a, int b);
extern void func_0AC910(int a, int b, int c, int d, int e, int f);
extern void func_0D0988(void);
extern void func_0D0B40(void);

void func_0D10A0(int a, int b)
{
    Rec *r;
    Snap s;
    int t;
    int i;

    r = &D_002164D8[D_00216224];
    if (r->w0 == 8)
        return;
    if (r->w58 == -1)
        return;
    if (r->b28) {
        r->b28--;
        b = 0;
        a = 0;
    }
    func_01B160(&s);
    if (s.w0 != 6) {
        t = 0;
        r->w54 = r->w54 < 1 ? 0 : r->w54 - 1;
        if (r->w54)
            t = r->w58;
        r->w58 = t;
        r->w68 = D_00216398 + D_00216224 * 0xA0 + t * 0x28;
    }
    if (!r->w68)
        return;
    func_0D0C40(a, b);
    if (D_002165B0[D_00216224])
        func_0AC910(D_00216224 + 1, 0xE0000000, 0x26, 0x26, 2, 0);
    func_0D0988();
    func_0D0B40();
    if (r->w0 == 4)
        return;
    if (r->b3C) {
        r->b3C--;
    } else if (r->b5C) {
        r->b65--;
        if ((signed char)r->b65 <= 0) {
            unsigned int cap = 5;
            r->b65 = 2;
            r->b64++;
            if (r->b64 > cap)
                r->b64 = cap;
        }
        for (i = 0; i < r->b64; i++) {
            unsigned int top = 0xFF;
            r->lv[i] += 0xCB;
            if (r->lv[i] > top)
                r->lv[i] = top;
        }
    }
    if (r->w58 == 2) {
        r->w60++;
        if (r->w60 >= 0x33) {
            r->w60 = 0;
            r->w14 = -1;
        }
    }
}
