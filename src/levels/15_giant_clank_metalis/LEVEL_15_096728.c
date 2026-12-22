/* RAC5 role
 * Symbol: func_096728
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_00151388 is not
 *   zero. It picks the first of three bands of D_001667C0 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_00151384 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_08A140 is the pixel length of a string.
 *   The label is either the buffer D_00151398 or the text returned by
 *   func_0F1378; when each is used is only known from the flag D_00151418.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x096728; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x096728 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_00151388;
extern float D_00151384;
extern int D_0015138C;
extern int D_00151390;
extern int D_00151380;
extern unsigned char D_00151418;
extern char D_00151398[];
extern int D_00144080;
extern TimerBand D_001667C0[3];
extern char D_001667A0[];
extern char D_001667A8[];
extern char D_001667B0[];
extern char D_001667B8[];
extern char D_0023FE68[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_089748(int font, float *offset);
extern char *func_0F1378(int id);
extern void func_089568(int color);
extern void func_08A188(short x, short y, const char *text);
extern void func_08AD28(short x, short y, const char *text, float advance, float width, float height);
extern void func_08A420(short x, short y, const char *text, float width, float height);
extern int func_08A140(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_096728(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_00151388 == 0)
        return;
    func_089748(D_00144080, 0);
    for (band = 0; band < 3; band++) {
        if (D_00151384 <= D_001667C0[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_00151384 - 1.0f) / D_001667C0[band].period);
    if (D_00151418)
        label = D_00151398;
    else
        label = func_0F1378(D_00151380);
    func_089568(WithAlpha(0xFFFFFF, D_00151388));
    func_08A188(D_0015138C, D_00151390, label);
    if (phase & 1)
        func_089568(WithAlpha(D_001667C0[band].odd_color, D_00151388));
    else
        func_089568(WithAlpha(D_001667C0[band].even_color, D_00151388));
    x = D_0015138C;
    minutes = (int)(D_00151384 / 60.0f);
    seconds = D_00151384 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_0023FE68, D_001667A0, minutes);
    func_08AD28((int)x, D_00151390 + 19, D_0023FE68, 18.0f, 1.5f, 1.5f);
    x += strlen(D_0023FE68) * 18.0f + -2.0f;
    func_08A420((int)x, D_00151390 + 19, D_001667A8, 1.5f, 1.5f);
    x += func_08A140(D_001667A8);
    sprintf(D_0023FE68, D_001667B0, whole);
    func_08AD28((int)x, D_00151390 + 19, D_0023FE68, 18.0f, 1.5f, 1.5f);
    x += strlen(D_0023FE68) * 18.0f;
    func_08A420((int)x, D_00151390 + 15, D_001667B8, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_0023FE68, D_001667B0, hundredths);
    func_08AD28((int)x, D_00151390 + 15, D_0023FE68, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
