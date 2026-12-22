/* RAC5 role
 * Symbol: func_0B6218
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_001FC708 is not
 *   zero. It picks the first of three bands of D_00212040 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_001FC704 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_0A9878 is the pixel length of a string.
 *   The label is either the buffer D_001FC718 or the text returned by
 *   func_1324B0; when each is used is only known from the flag D_001FC798.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0B6218; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0B6218 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_001FC708;
extern float D_001FC704;
extern int D_001FC70C;
extern int D_001FC710;
extern int D_001FC700;
extern unsigned char D_001FC798;
extern char D_001FC718[];
extern int D_001EF418;
extern TimerBand D_00212040[3];
extern char D_00212020[];
extern char D_00212028[];
extern char D_00212030[];
extern char D_00212038[];
extern char D_00328628[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0A8E80(int font, float *offset);
extern char *func_1324B0(int id);
extern void func_0A8CA0(int color);
extern void func_0A98C0(short x, short y, const char *text);
extern void func_0AA460(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A9B58(short x, short y, const char *text, float width, float height);
extern int func_0A9878(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0B6218(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_001FC708 == 0)
        return;
    func_0A8E80(D_001EF418, 0);
    for (band = 0; band < 3; band++) {
        if (D_001FC704 <= D_00212040[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_001FC704 - 1.0f) / D_00212040[band].period);
    if (D_001FC798)
        label = D_001FC718;
    else
        label = func_1324B0(D_001FC700);
    func_0A8CA0(WithAlpha(0xFFFFFF, D_001FC708));
    func_0A98C0(D_001FC70C, D_001FC710, label);
    if (phase & 1)
        func_0A8CA0(WithAlpha(D_00212040[band].odd_color, D_001FC708));
    else
        func_0A8CA0(WithAlpha(D_00212040[band].even_color, D_001FC708));
    x = D_001FC70C;
    minutes = (int)(D_001FC704 / 60.0f);
    seconds = D_001FC704 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_00328628, D_00212020, minutes);
    func_0AA460((int)x, D_001FC710 + 19, D_00328628, 18.0f, 1.5f, 1.5f);
    x += strlen(D_00328628) * 18.0f + -2.0f;
    func_0A9B58((int)x, D_001FC710 + 19, D_00212028, 1.5f, 1.5f);
    x += func_0A9878(D_00212028);
    sprintf(D_00328628, D_00212030, whole);
    func_0AA460((int)x, D_001FC710 + 19, D_00328628, 18.0f, 1.5f, 1.5f);
    x += strlen(D_00328628) * 18.0f;
    func_0A9B58((int)x, D_001FC710 + 15, D_00212038, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_00328628, D_00212030, hundredths);
    func_0AA460((int)x, D_001FC710 + 15, D_00328628, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
