/* RAC5 role
 * Symbol: func_0BCB28
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_002116C8 is not
 *   zero. It picks the first of three bands of D_00226FC0 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_002116C4 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_0B0188 is the pixel length of a string.
 *   The label is either the buffer D_002116D8 or the text returned by
 *   func_138860; when each is used is only known from the flag D_00211758.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0BCB28; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0BCB28 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_002116C8;
extern float D_002116C4;
extern int D_002116CC;
extern int D_002116D0;
extern int D_002116C0;
extern unsigned char D_00211758;
extern char D_002116D8[];
extern int D_00204098;
extern TimerBand D_00226FC0[3];
extern char D_00226FA0[];
extern char D_00226FA8[];
extern char D_00226FB0[];
extern char D_00226FB8[];
extern char D_0033FB28[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0AF790(int font, float *offset);
extern char *func_138860(int id);
extern void func_0AF5B0(int color);
extern void func_0B01D0(short x, short y, const char *text);
extern void func_0B0D70(short x, short y, const char *text, float advance, float width, float height);
extern void func_0B0468(short x, short y, const char *text, float width, float height);
extern int func_0B0188(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0BCB28(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_002116C8 == 0)
        return;
    func_0AF790(D_00204098, 0);
    for (band = 0; band < 3; band++) {
        if (D_002116C4 <= D_00226FC0[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_002116C4 - 1.0f) / D_00226FC0[band].period);
    if (D_00211758)
        label = D_002116D8;
    else
        label = func_138860(D_002116C0);
    func_0AF5B0(WithAlpha(0xFFFFFF, D_002116C8));
    func_0B01D0(D_002116CC, D_002116D0, label);
    if (phase & 1)
        func_0AF5B0(WithAlpha(D_00226FC0[band].odd_color, D_002116C8));
    else
        func_0AF5B0(WithAlpha(D_00226FC0[band].even_color, D_002116C8));
    x = D_002116CC;
    minutes = (int)(D_002116C4 / 60.0f);
    seconds = D_002116C4 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_0033FB28, D_00226FA0, minutes);
    func_0B0D70((int)x, D_002116D0 + 19, D_0033FB28, 18.0f, 1.5f, 1.5f);
    x += strlen(D_0033FB28) * 18.0f + -2.0f;
    func_0B0468((int)x, D_002116D0 + 19, D_00226FA8, 1.5f, 1.5f);
    x += func_0B0188(D_00226FA8);
    sprintf(D_0033FB28, D_00226FB0, whole);
    func_0B0D70((int)x, D_002116D0 + 19, D_0033FB28, 18.0f, 1.5f, 1.5f);
    x += strlen(D_0033FB28) * 18.0f;
    func_0B0468((int)x, D_002116D0 + 15, D_00226FB8, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_0033FB28, D_00226FB0, hundredths);
    func_0B0D70((int)x, D_002116D0 + 15, D_0033FB28, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
