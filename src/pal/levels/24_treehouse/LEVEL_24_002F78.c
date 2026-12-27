/* RAC5 role
 * Symbol: func_002F78
 * Name: SetCameraTarget
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Snap the camera target to a position or start a timed blend from its current
 *   position. Interrupting a blend with a nonpositive rate sets a 1/25 s interval.
 * Evidence: AttachPlayerObject requests a snap to the player position. The blend path
 *   saves the start and destination separately and sets flag 0x20000.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x002FA8
 */
typedef unsigned long u64;
typedef struct {
    float x, y, z;
} Vec3;
static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

typedef struct {
    unsigned char pad00[0x40];
    u64 flags;
    unsigned char pad48[0x16C - 0x48];
    Vec3 v16C;
    Vec3 v178;
    Vec3 v184;
    float f190;
    float f194;
    Vec3 v198;
} State;
extern State *D_001BFED4[1];

void func_002F78(float rate, Vec3 *pos, int snap)
{
    State *s;

    if (snap != 0 || ((unsigned char)(D_001BFED4[0]->flags >> 14) & 1) != 0) {
        s = D_001BFED4[0];
        s->v198 = *pos;
        s->v184 = D_001BFED4[0]->v198;
        s->v16C = D_001BFED4[0]->v184;
        D_001BFED4[0]->f190 = 1.0f;
        if ((unsigned char)(D_001BFED4[0]->flags >> 14) & 1) {
            D_001BFED4[0]->flags |= 0x100;
        }
        D_001BFED4[0]->flags &= ~0x20000ULL;
        return;
    }
    if (rate > 0.0f) {
        D_001BFED4[0]->v178 = D_001BFED4[0]->v16C;
        D_001BFED4[0]->v184 = *pos;
        D_001BFED4[0]->f190 = 0.0f;
        D_001BFED4[0]->f194 = rate;
        D_001BFED4[0]->flags |= 0x20000;
        return;
    }
    D_001BFED4[0]->v184 = *pos;
    if ((unsigned char)(D_001BFED4[0]->flags >> 17) & 1) {
        Copy3(&D_001BFED4[0]->v178.x, &D_001BFED4[0]->v16C.x);
        D_001BFED4[0]->f190 = 0.0f;
        D_001BFED4[0]->f194 = (1.0f / 25.0f);
        D_001BFED4[0]->flags &= ~0x20000ULL;
    }
}
