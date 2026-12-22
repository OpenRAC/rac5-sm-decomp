/* RAC5 role
 * Symbol: func_0B6000
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_00214D88 is not
 *   zero. It picks the first of three bands of D_0022AF40 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_00214D84 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_0A95F8 is the pixel length of a string.
 *   The label is either the buffer D_00214D98 or the text returned by
 *   func_130878; when each is used is only known from the flag D_00214E18.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0B6000; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0B6000 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_00214D88;
extern float D_00214D84;
extern int D_00214D8C;
extern int D_00214D90;
extern int D_00214D80;
extern unsigned char D_00214E18;
extern char D_00214D98[];
extern int D_00207A98;
extern TimerBand D_0022AF40[3];
extern char D_0022AF20[];
extern char D_0022AF28[];
extern char D_0022AF30[];
extern char D_0022AF38[];
extern char D_003434A8[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0A8C00(int font, float *offset);
extern char *func_130878(int id);
extern void func_0A8A20(int color);
extern void func_0A9640(short x, short y, const char *text);
extern void func_0AA1E0(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A98D8(short x, short y, const char *text, float width, float height);
extern int func_0A95F8(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0B6000(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_00214D88 == 0)
        return;
    func_0A8C00(D_00207A98, 0);
    for (band = 0; band < 3; band++) {
        if (D_00214D84 <= D_0022AF40[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_00214D84 - 1.0f) / D_0022AF40[band].period);
    if (D_00214E18)
        label = D_00214D98;
    else
        label = func_130878(D_00214D80);
    func_0A8A20(WithAlpha(0xFFFFFF, D_00214D88));
    func_0A9640(D_00214D8C, D_00214D90, label);
    if (phase & 1)
        func_0A8A20(WithAlpha(D_0022AF40[band].odd_color, D_00214D88));
    else
        func_0A8A20(WithAlpha(D_0022AF40[band].even_color, D_00214D88));
    x = D_00214D8C;
    minutes = (int)(D_00214D84 / 60.0f);
    seconds = D_00214D84 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_003434A8, D_0022AF20, minutes);
    func_0AA1E0((int)x, D_00214D90 + 19, D_003434A8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_003434A8) * 18.0f + -2.0f;
    func_0A98D8((int)x, D_00214D90 + 19, D_0022AF28, 1.5f, 1.5f);
    x += func_0A95F8(D_0022AF28);
    sprintf(D_003434A8, D_0022AF30, whole);
    func_0AA1E0((int)x, D_00214D90 + 19, D_003434A8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_003434A8) * 18.0f;
    func_0A98D8((int)x, D_00214D90 + 15, D_0022AF38, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_003434A8, D_0022AF30, hundredths);
    func_0AA1E0((int)x, D_00214D90 + 15, D_003434A8, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
