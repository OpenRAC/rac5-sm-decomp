/* RAC5 role
 * Symbol: func_029278
 * Name: EmitFragmentDebris
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: high
 * Behavior: Emit three particles at a detached piece using its speed and matching
 *   emission parameters of 1.2437811.
 * Evidence: BreakGroupPiece passes the piece position and speed scaled by the child
 *   settings. The count for EmitDebrisParticles is the floor of 3.015.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x029340
 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Block {
    Vec3 pos;
    float f0C;
    float f10;
    float f14;
    float f18;
    char *p1C;
    char *p20;
} Block;

extern char D_001A2028[];
extern char D_001E0450[];
extern char *D_001E0588;
extern float floorf(float a0);
extern void func_0E8550(char *a0, Block *a1, int a2, float f12, float f13);

void func_029278(Vec3 *in, float f12)
{
    Block b;
    char *s0;
    float fl;

    b.p1C = D_001A2028;
    b.p20 = D_001E0450;
    s0 = D_001E0588;
    b.pos = *in;
    b.f0C = f12 * 0.0f;
    b.f10 = f12 * 0.1f;
    b.f14 = f12;
    b.f18 = f12;
    fl = floorf(3.015000343322754f);
    if (0.0f < fl) {
        func_0E8550(s0, &b, (int)fl, 1.2437811f, 1.2437811f);
    }
}
