/* RAC5 role
 * Symbol: func_02BBB0
 * Name: UpdateSoundTestPreviewMatrix
 * Kind: descriptive
 * Subsystem: Audio / Sound test
 * Confidence: high
 * Behavior: Converts the current sound number, advances the preview angle by
 *   0.1 and copies the shared matrix into the menu matrix without its
 *   translation. It places the preview at the x and y of the selected row and
 *   variant with depth 10, applies an extra quarter turn when the variant flag
 *   asks for it, then the angle rotation, and composes the result into the
 *   menu matrix.
 * Evidence: D_001FC250 holds two variants per row and D_001E38DD selects the
 *   variant. func_11FBD8 and func_11FB48 build rotation matrices from an angle
 *   and func_120DF0 multiplies matrices. D_0021D6B0 is the sound-test menu
 *   state; the reason for the extra turn is not established.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x02BCC0
 */

/* LEVEL_05.REL:0x02BCC0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float m[16];
} Matrix;

typedef struct PositionalSound PositionalSound;

typedef struct {
    float m[16];
    unsigned char pad40[0x60];
    float scale;
    unsigned char preview[0x58];
    PositionalSound *sound;
    int sound_id;
    int selected;
    unsigned int frame;
} Menu;

typedef struct {
    float x;
    float y;
    float scale;
    float offset;
    unsigned char rotate;
    unsigned char pad11[3];
} Row;

typedef struct {
    Row variants[2];
} Set;

extern Menu D_0021D6B0;
extern Matrix D_00206CC0;
extern const Set D_001FC250[];
extern unsigned char D_001E38DD;
extern float D_001E38E8;

extern int func_024270(int a, int b);
extern void func_11FBD8(Matrix *m, float angle);
extern void func_11FB48(Matrix *m, float angle);
extern void func_120DF0(void *dst, void *a, void *b);

static __inline__ void Copy16(float *d, float *s)
{
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];
}

void func_02BBB0(void)
{
    Matrix local;
    Matrix rot;

    func_024270(D_0021D6B0.sound_id, -1);
    D_001E38E8 += (0.10000001f * STEP);
    Copy16(D_0021D6B0.m, D_00206CC0.m);
    D_0021D6B0.m[12] = D_001FC250[D_0021D6B0.selected].variants[D_001E38DD].x;
    D_0021D6B0.m[13] = D_001FC250[D_0021D6B0.selected].variants[D_001E38DD].y;
    D_0021D6B0.m[14] = 10.0f;
    local = D_00206CC0;
    local.m[13] = D_001FC250[D_0021D6B0.selected].variants[D_001E38DD].offset;
    if (D_001FC250[D_0021D6B0.selected].variants[D_001E38DD].rotate) {
        func_11FBD8(&rot, 1.5707964f);
        func_120DF0(&local, &local, &rot);
    }
    func_11FB48(&rot, D_001E38E8);
    func_120DF0(&local, &local, &rot);
    func_120DF0(&D_0021D6B0, &local, &D_0021D6B0);
}
