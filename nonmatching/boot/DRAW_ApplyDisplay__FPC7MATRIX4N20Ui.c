/* RAC5 role
 * Symbol: DRAW_ApplyDisplay__FPC7MATRIX4N20Ui
 * Name: ApplyDisplayMatrices
 * Kind: descriptive
 * Subsystem: Graphics / Display
 * Confidence: high
 * Behavior: Copies two matrices into each of two adjacent display slots for the
 *   selected index and configures both slots using the supplied projection scales.
 * Evidence: The two calls to func_01E78A38 use successive slots and the same scale
 *   values from f[0] and f[5].
 * Scope: SCUS_976.15, BOOT 0x01E78BA0, one provisional placement
 */

/* Isolated SN link at the USA BOOT address reproduces all 852 bytes
 * with gnu-ee-trial -O2 -G0 and the GNU assembler. No credit claimed. */
/* USA BOOT 0x01E78BA0. Port of the accepted level body
 * src/levels/01_pokitaru/DRAW_ApplyDisplay__FPC7MATRIX4N20Ui_LEVEL_01.c with
 * the measured boot call and data targets. Stores a pair of 4x4 matrices into
 * both slots of an indexed bank and registers each slot with its three scalar
 * parameters and the decomposed values. Provisional, no matching credit. */
typedef struct {
    unsigned char b[64];
} Mat;

typedef struct {
    char pad[0xE4];
} Slot;

extern char D_1F67F08[];

extern void func_01E93850(int *first, int *second, int *third, int *fourth);
extern void func_01E93818(int *first, int *second);
extern void func_01E78A38(Slot *s, float w, float f0, float f1, int a, int b, int c, int d, int e, int f, int idx);

void DRAW_ApplyDisplay__FPC7MATRIX4N20Ui(Mat *m0, float *f, Mat *m1, int idx)
{
    int v0, v1, v2, v3;
    int u0, u1;
    int x0, x1, x2, x3;
    int y0, y1;
    float f0;
    float f5;
    int off;
    Slot *sl;

    off = idx * 0x170C;
    f0 = f[0];
    f5 = f[5];
    *(Mat *)(D_1F67F08 + off) = *m0;
    *(Mat *)(D_1F67F08 + off + 0x40) = *m1;
    func_01E93850(&v0, &v1, &v2, &v3);
    func_01E93818(&u0, &u1);
    *(int *)(D_1F67F08 + off + 0x9C) = 0;
    sl = (Slot *)(D_1F67F08 + off - 0x40);
    func_01E78A38(sl, *(float *)(D_1F67F08 + off + 0x9C), f0, f5, v0, v1, v2, v3, u0, u1, idx);
    *(Mat *)(D_1F67F08 + off + 0xE4) = *m0;
    *(Mat *)(D_1F67F08 + off + 0x124) = *m1;
    func_01E93850(&x0, &x1, &x2, &x3);
    func_01E93818(&y0, &y1);
    *(int *)(D_1F67F08 + off + 0x180) = 0;
    func_01E78A38(sl + 1, *(float *)(D_1F67F08 + off + 0x180), f0, f5, x0, x1, x2, x3, y0, y1, idx);
}
