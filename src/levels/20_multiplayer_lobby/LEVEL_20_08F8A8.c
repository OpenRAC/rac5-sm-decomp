/* RAC5 role
 * Symbol: func_08F8A8
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_0010CE68 is not
 *   zero. It picks the first of three bands of D_00127DF0 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_0010CE64 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_082660 is the pixel length of a string.
 *   The label is either the buffer D_0010CE78 or the text returned by
 *   func_0E2118; when each is used is only known from the flag D_0010CEF8.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x08F8A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x08F8A8 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_0010CE68;
extern float D_0010CE64;
extern int D_0010CE6C;
extern int D_0010CE70;
extern int D_0010CE60;
extern unsigned char D_0010CEF8;
extern char D_0010CE78[];
extern int D_000FD588;
extern TimerBand D_00127DF0[3];
extern char D_00127DD0[];
extern char D_00127DD8[];
extern char D_00127DE0[];
extern char D_00127DE8[];
extern char D_00199DA8[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_081C38(int font, float *offset);
extern char *func_0E2118(int id);
extern void func_081A58(int color);
extern void func_0826A8(short x, short y, const char *text);
extern void func_083248(short x, short y, const char *text, float advance, float width, float height);
extern void func_082940(short x, short y, const char *text, float width, float height);
extern int func_082660(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_08F8A8(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_0010CE68 == 0)
        return;
    func_081C38(D_000FD588, 0);
    for (band = 0; band < 3; band++) {
        if (D_0010CE64 <= D_00127DF0[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_0010CE64 - 1.0f) / D_00127DF0[band].period);
    if (D_0010CEF8)
        label = D_0010CE78;
    else
        label = func_0E2118(D_0010CE60);
    func_081A58(WithAlpha(0xFFFFFF, D_0010CE68));
    func_0826A8(D_0010CE6C, D_0010CE70, label);
    if (phase & 1)
        func_081A58(WithAlpha(D_00127DF0[band].odd_color, D_0010CE68));
    else
        func_081A58(WithAlpha(D_00127DF0[band].even_color, D_0010CE68));
    x = D_0010CE6C;
    minutes = (int)(D_0010CE64 / 60.0f);
    seconds = D_0010CE64 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_00199DA8, D_00127DD0, minutes);
    func_083248((int)x, D_0010CE70 + 19, D_00199DA8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_00199DA8) * 18.0f + -2.0f;
    func_082940((int)x, D_0010CE70 + 19, D_00127DD8, 1.5f, 1.5f);
    x += func_082660(D_00127DD8);
    sprintf(D_00199DA8, D_00127DE0, whole);
    func_083248((int)x, D_0010CE70 + 19, D_00199DA8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_00199DA8) * 18.0f;
    func_082940((int)x, D_0010CE70 + 15, D_00127DE8, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_00199DA8, D_00127DE0, hundredths);
    func_083248((int)x, D_0010CE70 + 15, D_00199DA8, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
