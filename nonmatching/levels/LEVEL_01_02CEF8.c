/* RAC5 role
 * Symbol: func_02CEF8
 * Name: UpdateSoundTestPreviewMatrix
 * Kind: descriptive
 * Subsystem: Audio / Sound test
 * Confidence: high
 * Behavior: Positions the preview from the selected row and variant, advances
 *   its rotation angle and composes the result into the menu matrix.
 * Evidence: func_02C330 passes the updated matrix to SND_LevelUpdate.
 *   The variant flag selects an extra quarter turn before the angle rotation.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x02CEF8, 20 isolated links
 */

/* USA LEVEL_01.REL:0x02CEF8, 564 bytes. Pinned GNU EE and GNU as,
 * -O2 -G0. The read-only row table restores the load order across the
 * matrix and angle stores. The same object linked exactly at twenty USA
 * placements in isolation. Confirm the table contract with the other
 * readers and integrate reviewed bindings before promotion.
 * Provisional witness only. No matching credit.
 */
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

extern Menu D_002319B0;
extern Matrix D_00217DC0;
extern const Set D_0020D350[];
extern unsigned char D_001F455D;
extern float D_001F4568;

extern int func_0252D8(int a, int b);
extern void func_123F10(Matrix *m, float angle);
extern void func_123E80(Matrix *m, float angle);
extern void func_125128(void *dst, void *a, void *b);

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

void func_02CEF8(void)
{
    Matrix local;
    Matrix rot;

    func_0252D8(D_002319B0.sound_id, -1);
    D_001F4568 += 0.10000001f;
    Copy16(D_002319B0.m, D_00217DC0.m);
    D_002319B0.m[12] = D_0020D350[D_002319B0.selected].variants[D_001F455D].x;
    D_002319B0.m[13] = D_0020D350[D_002319B0.selected].variants[D_001F455D].y;
    D_002319B0.m[14] = 10.0f;
    local = D_00217DC0;
    local.m[13] = D_0020D350[D_002319B0.selected].variants[D_001F455D].offset;
    if (D_0020D350[D_002319B0.selected].variants[D_001F455D].rotate) {
        func_123F10(&rot, 1.5707964f);
        func_125128(&local, &local, &rot);
    }
    func_123E80(&rot, D_001F4568);
    func_125128(&local, &local, &rot);
    func_125128(&D_002319B0, &local, &D_002319B0);
}
