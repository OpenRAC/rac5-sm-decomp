/* RAC5 role
 * Symbol: func_0BBA20
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_00215BC8 is not
 *   zero. It picks the first of three bands of D_0022B9C0 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_00215BC4 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_0AEAC8 is the pixel length of a string.
 *   The label is either the buffer D_00215BD8 or the text returned by
 *   func_13E930; when each is used is only known from the flag D_00215C58.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0BBA20; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0BBA20 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_00215BC8;
extern float D_00215BC4;
extern int D_00215BCC;
extern int D_00215BD0;
extern int D_00215BC0;
extern unsigned char D_00215C58;
extern char D_00215BD8[];
extern int D_00208598;
extern TimerBand D_0022B9C0[3];
extern char D_0022B9A0[];
extern char D_0022B9A8[];
extern char D_0022B9B0[];
extern char D_0022B9B8[];
extern char D_00342E28[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0AE0D0(int font, float *offset);
extern char *func_13E930(int id);
extern void func_0ADEF0(int color);
extern void func_0AEB10(short x, short y, const char *text);
extern void func_0AF6B0(short x, short y, const char *text, float advance, float width, float height);
extern void func_0AEDA8(short x, short y, const char *text, float width, float height);
extern int func_0AEAC8(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0BBA20(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_00215BC8 == 0)
        return;
    func_0AE0D0(D_00208598, 0);
    for (band = 0; band < 3; band++) {
        if (D_00215BC4 <= D_0022B9C0[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_00215BC4 - 1.0f) / D_0022B9C0[band].period);
    if (D_00215C58)
        label = D_00215BD8;
    else
        label = func_13E930(D_00215BC0);
    func_0ADEF0(WithAlpha(0xFFFFFF, D_00215BC8));
    func_0AEB10(D_00215BCC, D_00215BD0, label);
    if (phase & 1)
        func_0ADEF0(WithAlpha(D_0022B9C0[band].odd_color, D_00215BC8));
    else
        func_0ADEF0(WithAlpha(D_0022B9C0[band].even_color, D_00215BC8));
    x = D_00215BCC;
    minutes = (int)(D_00215BC4 / 60.0f);
    seconds = D_00215BC4 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_00342E28, D_0022B9A0, minutes);
    func_0AF6B0((int)x, D_00215BD0 + 19, D_00342E28, 18.0f, 1.5f, 1.5f);
    x += strlen(D_00342E28) * 18.0f + -2.0f;
    func_0AEDA8((int)x, D_00215BD0 + 19, D_0022B9A8, 1.5f, 1.5f);
    x += func_0AEAC8(D_0022B9A8);
    sprintf(D_00342E28, D_0022B9B0, whole);
    func_0AF6B0((int)x, D_00215BD0 + 19, D_00342E28, 18.0f, 1.5f, 1.5f);
    x += strlen(D_00342E28) * 18.0f;
    func_0AEDA8((int)x, D_00215BD0 + 15, D_0022B9B8, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_00342E28, D_0022B9B0, hundredths);
    func_0AF6B0((int)x, D_00215BD0 + 15, D_00342E28, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
