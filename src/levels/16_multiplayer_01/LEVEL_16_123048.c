/* RAC5 role
 * Symbol: func_123048
 * Name: DrawMenuColumn
 * Kind: descriptive
 * Subsystem: HUD and menus / Multiplayer
 * Confidence: medium
 * Behavior: Draws the five entries of one of two menu columns. While the
 *   scroll counter of the column is not zero it moves it one step to zero,
 *   shifts each entry sideways by a cosine ease, sets a grey level that falls
 *   off with the distance from the centre, draws it and restores its position.
 *   At rest it draws the entries as they are, with the selected one in the
 *   grey level taken from the alpha of func_0A1420. The second argument is not
 *   read.
 * Evidence: The counter at D_001BC910 is compared with the length D_001BC9A0
 *   inside cosf, the index is compared with D_001BC908, the byte color is
 *   packed into the color word of the 0x100 byte entry, and each entry goes to
 *   func_122698 with the column and the bounds of the layout id. What the
 *   entries show is unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x123048; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x123048 */
typedef struct {
    long field_00;
    char pad_08[0x84];
    float x;
    char pad_90[0x10];
    unsigned int color;
    char pad_A4[0x5C];
} Entry;

typedef struct {
    int values[4];
} Bounds;

extern int D_001BC908[2];
extern float D_001BC910[2];
extern float D_001BC9A0;
extern int D_001BC9B8[2];
extern char D_001AAAB0[];
extern Entry D_002E2040[2][5];

extern float cosf(float x);
extern double func_196DE0(float x);
extern int func_196910(double a, double b);
extern double func_196380(double a, double b);
extern int func_196690(int, int);
extern int func_196AF0(int);
extern unsigned int func_09CDF8(int id, Bounds *bounds, float delta);
extern unsigned int func_0A1420(void *state);
extern void func_122698(int column, Entry *entry, Bounds *bounds);

static inline double Abs(double x)
{
    if (func_196910(x, 0.0) < 0)
        x = func_196380(0.0, x);
    return x;
}

static inline float Clamp01(float value)
{
    if (value < 0.0f)
        value = 0.0f;
    if (value > 1.0f)
        value = 1.0f;
    return value;
}

static inline unsigned int Gray(float level)
{
    int value = (int)(level * 255.0f);
    int pair = value | value << 8;

    return pair << 16 | pair | 0xFF000000;
}

void func_123048(int column, int unused)
{
    Bounds bounds;
    unsigned int alpha;
    unsigned int i;

    func_09CDF8(D_001BC9B8[column], &bounds, 0.0f);
    if (D_001BC910[column] > 0.0f)
        D_001BC910[column] -= 1.0f;
    else if (D_001BC910[column] < 0.0f)
        D_001BC910[column] += 1.0f;
    alpha = func_0A1420(D_001AAAB0) & 0xFF000000;
    for (i = 0; i < 5; i++) {
        float offset = 0.0f; /* FAKEMATCH: the first value is never read; it only decides which values stay in registers; without it the code is 4 bytes longer */

        if (D_001BC910[column] != 0.0f) {
            float x = D_002E2040[column][i].x;
            float level;

            if (D_001BC910[column] > 0.0f)
                offset = (cosf(3.1415927f - D_001BC910[column] * 3.1415927f / D_001BC9A0) + 1.0f) * 0.5f;
            else
                offset = -(cosf(3.1415927f - D_001BC910[column] * -3.1415927f / D_001BC9A0) + 1.0f) * 0.5f;
            D_002E2040[column][i].x += offset * 0.8f;
            level = Clamp01(((float (*)(double x))func_196AF0)(func_196380(1.0, ((double (*)(double a, double b))func_196690)(Abs(func_196DE0(D_002E2040[column][i].x - 0.0f)), 1.600000023841858))));
            D_002E2040[column][i].color = Gray(level);
            func_122698(column, &D_002E2040[column][i], &bounds);
            D_002E2040[column][i].x = x;
        } else {
            if (i == D_001BC908[column]) {
                alpha = alpha >> 24;
                D_002E2040[column][i].color = alpha | alpha << 8 | alpha << 16 | 0xFF000000;
            }
            func_122698(column, &D_002E2040[column][i], &bounds);
        }
    }
}
