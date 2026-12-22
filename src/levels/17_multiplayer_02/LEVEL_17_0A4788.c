/* RAC5 role
 * Symbol: func_0A4788
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_0019DD88 is not
 *   zero. It picks the first of three bands of D_001BA1F0 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_0019DD84 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_097460 is the pixel length of a string.
 *   The label is either the buffer D_0019DD98 or the text returned by
 *   func_10E8A8; when each is used is only known from the flag D_0019DE18.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0A4788; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0A4788 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_0019DD88;
extern float D_0019DD84;
extern int D_0019DD8C;
extern int D_0019DD90;
extern int D_0019DD80;
extern unsigned char D_0019DE18;
extern char D_0019DD98[];
extern int D_0018E4A0;
extern TimerBand D_001BA1F0[3];
extern char D_001BA1D0[];
extern char D_001BA1D8[];
extern char D_001BA1E0[];
extern char D_001BA1E8[];
extern char D_00267868[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_096A38(int font, float *offset);
extern char *func_10E8A8(int id);
extern void func_096858(int color);
extern void func_0974A8(short x, short y, const char *text);
extern void func_098048(short x, short y, const char *text, float advance, float width, float height);
extern void func_097740(short x, short y, const char *text, float width, float height);
extern int func_097460(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0A4788(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_0019DD88 == 0)
        return;
    func_096A38(D_0018E4A0, 0);
    for (band = 0; band < 3; band++) {
        if (D_0019DD84 <= D_001BA1F0[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_0019DD84 - 1.0f) / D_001BA1F0[band].period);
    if (D_0019DE18)
        label = D_0019DD98;
    else
        label = func_10E8A8(D_0019DD80);
    func_096858(WithAlpha(0xFFFFFF, D_0019DD88));
    func_0974A8(D_0019DD8C, D_0019DD90, label);
    if (phase & 1)
        func_096858(WithAlpha(D_001BA1F0[band].odd_color, D_0019DD88));
    else
        func_096858(WithAlpha(D_001BA1F0[band].even_color, D_0019DD88));
    x = D_0019DD8C;
    minutes = (int)(D_0019DD84 / 60.0f);
    seconds = D_0019DD84 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_00267868, D_001BA1D0, minutes);
    func_098048((int)x, D_0019DD90 + 19, D_00267868, 18.0f, 1.5f, 1.5f);
    x += strlen(D_00267868) * 18.0f + -2.0f;
    func_097740((int)x, D_0019DD90 + 19, D_001BA1D8, 1.5f, 1.5f);
    x += func_097460(D_001BA1D8);
    sprintf(D_00267868, D_001BA1E0, whole);
    func_098048((int)x, D_0019DD90 + 19, D_00267868, 18.0f, 1.5f, 1.5f);
    x += strlen(D_00267868) * 18.0f;
    func_097740((int)x, D_0019DD90 + 15, D_001BA1E8, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_00267868, D_001BA1E0, hundredths);
    func_098048((int)x, D_0019DD90 + 15, D_00267868, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
