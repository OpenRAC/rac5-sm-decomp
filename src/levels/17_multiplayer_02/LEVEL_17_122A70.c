/* RAC5 role
 * Symbol: func_122A70
 * Name: DrawMenuColumn
 * Kind: descriptive
 * Subsystem: HUD and menus / Multiplayer
 * Confidence: medium
 * Behavior: Draws the five entries of one of two menu columns. While the
 *   scroll counter of the column is not zero it moves it one step to zero,
 *   shifts each entry sideways by a cosine ease, sets a grey level that falls
 *   off with the distance from the centre, draws it and restores its position.
 *   At rest it draws the entries as they are, with the selected one in the
 *   grey level taken from the alpha of func_0A0918. The second argument is not
 *   read.
 * Evidence: The counter at D_001AFF08 is compared with the length D_001AFF98
 *   inside cosf, the index is compared with D_001AFF00, the byte color is
 *   packed into the color word of the 0x100 byte entry, and each entry goes to
 *   func_1220C0 with the column and the bounds of the layout id. What the
 *   entries show is unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x122A70; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x122A70 */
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

extern int D_001AFF00[2];
extern float D_001AFF08[2];
extern float D_001AFF98;
extern int D_001AFFB0[2];
extern char D_0019E0B0[];
extern Entry D_002D3340[2][5];

extern float cosf(float x);
extern double func_18A428(float x);
extern int func_189F58(double a, double b);
extern double func_1899C8(double a, double b);
extern int func_189CD8(int, int);
extern int func_18A138(int);
extern unsigned int func_09C2F0(int id, Bounds *bounds, float delta);
extern unsigned int func_0A0918(void *state);
extern void func_1220C0(int column, Entry *entry, Bounds *bounds);

static inline double Abs(double x)
{
    if (func_189F58(x, 0.0) < 0)
        x = func_1899C8(0.0, x);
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

void func_122A70(int column, int unused)
{
    Bounds bounds;
    unsigned int alpha;
    unsigned int i;

    func_09C2F0(D_001AFFB0[column], &bounds, 0.0f);
    if (D_001AFF08[column] > 0.0f)
        D_001AFF08[column] -= 1.0f;
    else if (D_001AFF08[column] < 0.0f)
        D_001AFF08[column] += 1.0f;
    alpha = func_0A0918(D_0019E0B0) & 0xFF000000;
    for (i = 0; i < 5; i++) {
        float offset = 0.0f; /* FAKEMATCH: the first value is never read; it only decides which values stay in registers; without it the code is 4 bytes longer */

        if (D_001AFF08[column] != 0.0f) {
            float x = D_002D3340[column][i].x;
            float level;

            if (D_001AFF08[column] > 0.0f)
                offset = (cosf(3.1415927f - D_001AFF08[column] * 3.1415927f / D_001AFF98) + 1.0f) * 0.5f;
            else
                offset = -(cosf(3.1415927f - D_001AFF08[column] * -3.1415927f / D_001AFF98) + 1.0f) * 0.5f;
            D_002D3340[column][i].x += offset * 0.8f;
            level = Clamp01(((float (*)(double x))func_18A138)(func_1899C8(1.0, ((double (*)(double a, double b))func_189CD8)(Abs(func_18A428(D_002D3340[column][i].x - 0.0f)), 1.600000023841858))));
            D_002D3340[column][i].color = Gray(level);
            func_1220C0(column, &D_002D3340[column][i], &bounds);
            D_002D3340[column][i].x = x;
        } else {
            if (i == D_001AFF00[column]) {
                alpha = alpha >> 24;
                D_002D3340[column][i].color = alpha | alpha << 8 | alpha << 16 | 0xFF000000;
            }
            func_1220C0(column, &D_002D3340[column][i], &bounds);
        }
    }
}
