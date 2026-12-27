/* RAC5 role
 * Symbol: func_028D78
 * Name: EmitFragmentDebris
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: high
 * Behavior: Emit three particles at a detached piece using its speed and matching
 *   emission parameters of 1.2437811.
 * Evidence: BreakGroupPiece passes the piece position and speed scaled by the child
 *   settings. The count for EmitDebrisParticles is the floor of 3.015.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x028E10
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

extern char D_001C5178[];
extern char D_001FD650[];
extern char *D_001FD788;
extern float floorf(float a0);
extern void func_0F6EC8(char *a0, Block *a1, int a2, float f12, float f13);

void func_028D78(Vec3 *in, float f12)
{
    Block b;
    char *s0;
    float fl;

    b.p1C = D_001C5178;
    b.p20 = D_001FD650;
    s0 = D_001FD788;
    b.pos = *in;
    b.f0C = f12 * 0.0f;
    b.f10 = f12 * 0.1f;
    b.f14 = f12;
    b.f18 = f12;
    fl = floorf(3.015000343322754f);
    if (0.0f < fl) {
        func_0F6EC8(s0, &b, (int)fl, 1.2437811f, 1.2437811f);
    }
}
