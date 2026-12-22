/* RAC5 role
 * Symbol: func_0A4768
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_0015BA88 is not
 *   zero. It picks the first of three bands of D_0016F4C0 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_0015BA84 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_097E88 is the pixel length of a string.
 *   The label is either the buffer D_0015BA98 or the text returned by
 *   func_109980; when each is used is only known from the flag D_0015BB18.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A4768; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A4768 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_0015BA88;
extern float D_0015BA84;
extern int D_0015BA8C;
extern int D_0015BA90;
extern int D_0015BA80;
extern unsigned char D_0015BB18;
extern char D_0015BA98[];
extern int D_0014E798;
extern TimerBand D_0016F4C0[3];
extern char D_0016F4A0[];
extern char D_0016F4A8[];
extern char D_0016F4B0[];
extern char D_0016F4B8[];
extern char D_0027E1E8[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_097490(int font, float *offset);
extern char *func_109980(int id);
extern void func_0972B0(int color);
extern void func_097ED0(short x, short y, const char *text);
extern void func_098A70(short x, short y, const char *text, float advance, float width, float height);
extern void func_098168(short x, short y, const char *text, float width, float height);
extern int func_097E88(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0A4768(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_0015BA88 == 0)
        return;
    func_097490(D_0014E798, 0);
    for (band = 0; band < 3; band++) {
        if (D_0015BA84 <= D_0016F4C0[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_0015BA84 - 1.0f) / D_0016F4C0[band].period);
    if (D_0015BB18)
        label = D_0015BA98;
    else
        label = func_109980(D_0015BA80);
    func_0972B0(WithAlpha(0xFFFFFF, D_0015BA88));
    func_097ED0(D_0015BA8C, D_0015BA90, label);
    if (phase & 1)
        func_0972B0(WithAlpha(D_0016F4C0[band].odd_color, D_0015BA88));
    else
        func_0972B0(WithAlpha(D_0016F4C0[band].even_color, D_0015BA88));
    x = D_0015BA8C;
    minutes = (int)(D_0015BA84 / 60.0f);
    seconds = D_0015BA84 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_0027E1E8, D_0016F4A0, minutes);
    func_098A70((int)x, D_0015BA90 + 19, D_0027E1E8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_0027E1E8) * 18.0f + -2.0f;
    func_098168((int)x, D_0015BA90 + 19, D_0016F4A8, 1.5f, 1.5f);
    x += func_097E88(D_0016F4A8);
    sprintf(D_0027E1E8, D_0016F4B0, whole);
    func_098A70((int)x, D_0015BA90 + 19, D_0027E1E8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_0027E1E8) * 18.0f;
    func_098168((int)x, D_0015BA90 + 15, D_0016F4B8, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_0027E1E8, D_0016F4B0, hundredths);
    func_098A70((int)x, D_0015BA90 + 15, D_0027E1E8, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
