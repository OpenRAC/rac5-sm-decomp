/* USA LEVEL_01.REL [0x0B3750, 0x0B39C8).
 * pinned/gnu-ee-trial. Linked body 624 B, retail body 632 B.
 * 68 differing words, first difference +0x4C.
 * -quiet -O2 -G0. 13 reviewed placements.
 * Recover the original duration calculation shape. A separate trial without the zero-
 * division guard shortened the body and increased the mismatch count.
 */
struct ScoreOverlay {
    char pad_00[0x20];
    unsigned int flags;
    char pad_24[0x30];
};

struct ScoreFade {
    int elapsed;
    float scale;
    float step;
    unsigned char complete;
};

extern unsigned char *D_001F3FAC;
extern int D_001FC2B8[];
extern int D_001FC2C0[];
extern int D_001FC2D0[];
extern char *D_001FC2D8[];
extern unsigned char D_001FC2F8[];
extern unsigned char D_001FC300[];
extern int D_001FC308[];
extern struct ScoreOverlay D_00327B50[];
extern struct ScoreFade D_00327C60[];
extern char D_00327C80[][1024];

extern unsigned int strlen(const char *);
extern int sprintf(char *, const char *, ...);
extern int func_0B3738(void);
extern char *func_1323B8(int);
extern void func_0B3580(int);
extern int func_0B6020(int);

int func_0B3750(unsigned int slot, int message, const char *value, unsigned int duration)
{
    unsigned char *shown = D_001F3FAC - (message - 0x1960);
    char *format;
    char *text;
    unsigned int format_length;
    unsigned int value_length;
    int style;
    struct ScoreFade *fade;

    if (!func_0B3738() || *shown)
        return 0;

    *shown = 1;
    format = func_1323B8(message);
    format_length = strlen(format);
    value_length = strlen(value);
    text = D_00327C80[slot];
    sprintf(text, format, value);
    D_001FC2D8[slot] = text;
    if (duration == 0xffffffffu)
        D_001FC2D0[slot] = (int)((float)(((format_length + value_length) / 5) * 30)
                                 * 0.016667f * 30.0f);
    else
        D_001FC2D0[slot] = duration;

    if (D_001FC308[slot] != message) {
        D_001FC308[slot] = message;
        D_001FC2F8[slot] = 1;
    }
    style = D_001FC2B8[slot];
    D_00327B50[slot].flags |= 3;
    D_001FC300[slot] = 1;
    D_001FC2C0[slot] = style;
    func_0B3580(slot);
    fade = &D_00327C60[slot];
    fade->elapsed = 0;
    fade->complete = 0;
    fade->scale = 1.0f;
    fade->step = 0.1f;
    if (D_001FC2F8[slot]) {
        D_001FC2F8[slot] = 0;
        func_0B6020(3);
    }
    return 1;
}
