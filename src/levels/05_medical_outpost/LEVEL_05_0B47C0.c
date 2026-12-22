/* RAC5 role
 * Symbol: func_0B47C0
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_001EBA88 is not
 *   zero. It picks the first of three bands of D_00200F40 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_001EBA84 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_0A7E38 is the pixel length of a string.
 *   The label is either the buffer D_001EBA98 or the text returned by
 *   func_12DE28; when each is used is only known from the flag D_001EBB18.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0B47C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0B47C0 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_001EBA88;
extern float D_001EBA84;
extern int D_001EBA8C;
extern int D_001EBA90;
extern int D_001EBA80;
extern unsigned char D_001EBB18;
extern char D_001EBA98[];
extern int D_001DE798;
extern TimerBand D_00200F40[3];
extern char D_00200F20[];
extern char D_00200F28[];
extern char D_00200F30[];
extern char D_00200F38[];
extern char D_003144E8[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0A7440(int font, float *offset);
extern char *func_12DE28(int id);
extern void func_0A7260(int color);
extern void func_0A7E80(short x, short y, const char *text);
extern void func_0A8A20(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A8118(short x, short y, const char *text, float width, float height);
extern int func_0A7E38(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0B47C0(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_001EBA88 == 0)
        return;
    func_0A7440(D_001DE798, 0);
    for (band = 0; band < 3; band++) {
        if (D_001EBA84 <= D_00200F40[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_001EBA84 - 1.0f) / D_00200F40[band].period);
    if (D_001EBB18)
        label = D_001EBA98;
    else
        label = func_12DE28(D_001EBA80);
    func_0A7260(WithAlpha(0xFFFFFF, D_001EBA88));
    func_0A7E80(D_001EBA8C, D_001EBA90, label);
    if (phase & 1)
        func_0A7260(WithAlpha(D_00200F40[band].odd_color, D_001EBA88));
    else
        func_0A7260(WithAlpha(D_00200F40[band].even_color, D_001EBA88));
    x = D_001EBA8C;
    minutes = (int)(D_001EBA84 / 60.0f);
    seconds = D_001EBA84 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_003144E8, D_00200F20, minutes);
    func_0A8A20((int)x, D_001EBA90 + 19, D_003144E8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_003144E8) * 18.0f + -2.0f;
    func_0A8118((int)x, D_001EBA90 + 19, D_00200F28, 1.5f, 1.5f);
    x += func_0A7E38(D_00200F28);
    sprintf(D_003144E8, D_00200F30, whole);
    func_0A8A20((int)x, D_001EBA90 + 19, D_003144E8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_003144E8) * 18.0f;
    func_0A8118((int)x, D_001EBA90 + 15, D_00200F38, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_003144E8, D_00200F30, hundredths);
    func_0A8A20((int)x, D_001EBA90 + 15, D_003144E8, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
