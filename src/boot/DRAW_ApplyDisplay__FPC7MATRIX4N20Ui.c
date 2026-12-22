/* RAC5 role
 * Symbol: DRAW_ApplyDisplay__FPC7MATRIX4N20Ui
 * Name: DRAW_ApplyDisplay
 * Kind: recovered
 * Subsystem: Graphics / Display
 * Confidence: high
 * Behavior: Copies two matrices into each of two adjacent display slots of the
 *   selected context and configures both slots from the current viewport, the
 *   current offset and the supplied projection scales.
 * Evidence: The boot symbol table names this address. The two calls to
 *   func_01E78A38 use successive slots and the same scale values from f[0] and
 *   f[5]. VRAM_GetViewport__FPiN30 and VRAM_GetOffset__FPiT0 supply the
 *   integer arguments.
 * Scope: SCUS_976.15, BOOT 0x01E78BA0, one placement
 */

/* USA boot 0x01E78BA0, 852 bytes. Same body as the accepted
 * src/levels/01_pokitaru/DRAW_ApplyDisplay__FPC7MATRIX4N20Ui_LEVEL_01.c, with
 * the boot calls and data. The slot pointer starts 0x40 bytes before the
 * matrix pair.
 */
typedef struct {
    unsigned char b[64];
} Mat;

typedef struct {
    char pad[0xE4];
} Slot;

extern char D_01F67F08[];

extern void VRAM_GetViewport__FPiN30(int *first, int *second, int *third, int *fourth);
extern void VRAM_GetOffset__FPiT0(int *first, int *second);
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
    *(Mat *)(D_01F67F08 + off) = *m0;
    *(Mat *)(D_01F67F08 + off + 0x40) = *m1;
    VRAM_GetViewport__FPiN30(&v0, &v1, &v2, &v3);
    VRAM_GetOffset__FPiT0(&u0, &u1);
    *(int *)(D_01F67F08 + off + 0x9C) = 0;
    sl = (Slot *)(D_01F67F08 + off - 0x40);
    func_01E78A38(sl, *(float *)(D_01F67F08 + off + 0x9C), f0, f5, v0, v1, v2, v3, u0, u1, idx);
    *(Mat *)(D_01F67F08 + off + 0xE4) = *m0;
    *(Mat *)(D_01F67F08 + off + 0x124) = *m1;
    VRAM_GetViewport__FPiN30(&x0, &x1, &x2, &x3);
    VRAM_GetOffset__FPiT0(&y0, &y1);
    *(int *)(D_01F67F08 + off + 0x180) = 0;
    func_01E78A38(sl + 1, *(float *)(D_01F67F08 + off + 0x180), f0, f5, x0, x1, x2, x3, y0, y1, idx);
}
