/* RAC5 role
 * Symbol: func_12B0A0
 * Name: InitBeeMineThrow
 * Kind: descriptive
 * Subsystem: Weapons / Bee Mine Glove
 * Confidence: high
 * Behavior: Resets the shared vector and sets up the mine trajectory for a nonnull
 *   argument and ID 0xFFFF. Sets the drop to 1.25 and launch speed to 0.96.
 * Evidence: func_12AC80 uses gravity from D_002D3E48 to reach a lower landing point and
 *   passes the fixed speed to func_1280F0 otherwise.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x12C320
 */
typedef struct { float f[2]; int flag; } Vec12;
typedef struct { int a, b, c; float d; } Head;
typedef struct {
    Vec12 v;
    float f0C, f10, f14, f18, f1C, f20;
    unsigned char f24;
} Body;

extern Head D_002D3E38;
extern Body D_002D3E48;
extern float D_001C41D8;
extern Vec12 D_001C43E0;
extern void *memset(void *s, int c, unsigned int n);

void func_12B0A0(void *p, int flag) {
    if (flag == 0xFFFF && p != 0) {
        D_002D3E38.a = 0;
        D_002D3E38.b = 0;
        D_002D3E38.c = 0;
        D_002D3E38.d = 1.0f;
        memset(&D_002D3E48, 0, 40);
        D_002D3E48.v = D_001C43E0;
        D_002D3E48.f0C = 1.25f;
        D_002D3E48.f10 = D_001C41D8;
        D_002D3E48.f14 = 0.96f;
        D_002D3E48.f18 = 0.7f;
        D_002D3E48.f1C = 0.99215674f;
        D_002D3E48.f20 = -0.125f;
        D_002D3E48.f24 = 1;
    }
}
