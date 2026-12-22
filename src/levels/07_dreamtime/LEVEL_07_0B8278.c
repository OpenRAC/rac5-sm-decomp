/* RAC5 role
 * Symbol: func_0B8278
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_00210A08 is not
 *   zero. It picks the first of three bands of D_00226D40 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_00210A04 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_0AB878 is the pixel length of a string.
 *   The label is either the buffer D_00210A18 or the text returned by
 *   func_1354B0; when each is used is only known from the flag D_00210A98.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0B8278; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0B8278 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_00210A08;
extern float D_00210A04;
extern int D_00210A0C;
extern int D_00210A10;
extern int D_00210A00;
extern unsigned char D_00210A98;
extern char D_00210A18[];
extern int D_00203718;
extern TimerBand D_00226D40[3];
extern char D_00226D20[];
extern char D_00226D28[];
extern char D_00226D30[];
extern char D_00226D38[];
extern char D_0033DF28[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0AAE80(int font, float *offset);
extern char *func_1354B0(int id);
extern void func_0AACA0(int color);
extern void func_0AB8C0(short x, short y, const char *text);
extern void func_0AC460(short x, short y, const char *text, float advance, float width, float height);
extern void func_0ABB58(short x, short y, const char *text, float width, float height);
extern int func_0AB878(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0B8278(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_00210A08 == 0)
        return;
    func_0AAE80(D_00203718, 0);
    for (band = 0; band < 3; band++) {
        if (D_00210A04 <= D_00226D40[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_00210A04 - 1.0f) / D_00226D40[band].period);
    if (D_00210A98)
        label = D_00210A18;
    else
        label = func_1354B0(D_00210A00);
    func_0AACA0(WithAlpha(0xFFFFFF, D_00210A08));
    func_0AB8C0(D_00210A0C, D_00210A10, label);
    if (phase & 1)
        func_0AACA0(WithAlpha(D_00226D40[band].odd_color, D_00210A08));
    else
        func_0AACA0(WithAlpha(D_00226D40[band].even_color, D_00210A08));
    x = D_00210A0C;
    minutes = (int)(D_00210A04 / 60.0f);
    seconds = D_00210A04 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_0033DF28, D_00226D20, minutes);
    func_0AC460((int)x, D_00210A10 + 19, D_0033DF28, 18.0f, 1.5f, 1.5f);
    x += strlen(D_0033DF28) * 18.0f + -2.0f;
    func_0ABB58((int)x, D_00210A10 + 19, D_00226D28, 1.5f, 1.5f);
    x += func_0AB878(D_00226D28);
    sprintf(D_0033DF28, D_00226D30, whole);
    func_0AC460((int)x, D_00210A10 + 19, D_0033DF28, 18.0f, 1.5f, 1.5f);
    x += strlen(D_0033DF28) * 18.0f;
    func_0ABB58((int)x, D_00210A10 + 15, D_00226D38, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_0033DF28, D_00226D30, hundredths);
    func_0AC460((int)x, D_00210A10 + 15, D_0033DF28, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
