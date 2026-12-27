/* RAC5 role
 * Symbol: func_02B2D8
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
 * Evidence: D_001FC1D0 holds two variants per row and D_001E345D selects the
 *   variant. func_11A578 and func_11A4E8 build rotation matrices from an angle
 *   and func_11B638 multiplies matrices. D_0021E730 is the sound-test menu
 *   state; the reason for the extra turn is not established.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x02B3E8
 */

/* LEVEL_06.REL:0x02B3E8 */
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

extern Menu D_0021E730;
extern Matrix D_00206C40;
extern const Set D_001FC1D0[];
extern unsigned char D_001E345D;
extern float D_001E3468;

extern int func_0239E0(int a, int b);
extern void func_11A578(Matrix *m, float angle);
extern void func_11A4E8(Matrix *m, float angle);
extern void func_11B638(void *dst, void *a, void *b);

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

void func_02B2D8(void)
{
    Matrix local;
    Matrix rot;

    func_0239E0(D_0021E730.sound_id, -1);
    D_001E3468 += (0.10000001f * STEP);
    Copy16(D_0021E730.m, D_00206C40.m);
    D_0021E730.m[12] = D_001FC1D0[D_0021E730.selected].variants[D_001E345D].x;
    D_0021E730.m[13] = D_001FC1D0[D_0021E730.selected].variants[D_001E345D].y;
    D_0021E730.m[14] = 10.0f;
    local = D_00206C40;
    local.m[13] = D_001FC1D0[D_0021E730.selected].variants[D_001E345D].offset;
    if (D_001FC1D0[D_0021E730.selected].variants[D_001E345D].rotate) {
        func_11A578(&rot, 1.5707964f);
        func_11B638(&local, &local, &rot);
    }
    func_11A4E8(&rot, D_001E3468);
    func_11B638(&local, &local, &rot);
    func_11B638(&D_0021E730, &local, &D_0021E730);
}
