/* RAC5 role
 * Symbol: func_027488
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
 * Evidence: D_0016A7D0 holds two variants per row and D_001538DD selects the
 *   variant. func_0FD0C0 and func_0FD030 build rotation matrices from an angle
 *   and func_0FD6F8 multiplies matrices. D_001835B0 is the sound-test menu
 *   state; the reason for the extra turn is not established.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x027538
 */

/* LEVEL_22.REL:0x027538 */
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

extern Menu D_001835B0;
extern Matrix D_00175240;
extern const Set D_0016A7D0[];
extern unsigned char D_001538DD;
extern float D_001538E8;

extern int func_0200B8(int a, int b);
extern void func_0FD0C0(Matrix *m, float angle);
extern void func_0FD030(Matrix *m, float angle);
extern void func_0FD6F8(void *dst, void *a, void *b);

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

void func_027488(void)
{
    Matrix local;
    Matrix rot;

    func_0200B8(D_001835B0.sound_id, -1);
    D_001538E8 += (0.10000001f * STEP);
    Copy16(D_001835B0.m, D_00175240.m);
    D_001835B0.m[12] = D_0016A7D0[D_001835B0.selected].variants[D_001538DD].x;
    D_001835B0.m[13] = D_0016A7D0[D_001835B0.selected].variants[D_001538DD].y;
    D_001835B0.m[14] = 10.0f;
    local = D_00175240;
    local.m[13] = D_0016A7D0[D_001835B0.selected].variants[D_001538DD].offset;
    if (D_0016A7D0[D_001835B0.selected].variants[D_001538DD].rotate) {
        func_0FD0C0(&rot, 1.5707964f);
        func_0FD6F8(&local, &local, &rot);
    }
    func_0FD030(&rot, D_001538E8);
    func_0FD6F8(&local, &local, &rot);
    func_0FD6F8(&D_001835B0, &local, &D_001835B0);
}
