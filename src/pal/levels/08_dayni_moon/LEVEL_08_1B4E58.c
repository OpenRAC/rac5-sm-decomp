/* RAC5 role
 * Symbol: func_1B4E58
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Sets global defaults for a nonzero request with priority 0xFFFF.
 *   Scales decay for 25 frames per second.
 * Evidence: The initializer uses powf and writes D_003E7BD8. The effect name
 *   and some field meanings are unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1B62F8
 */

typedef struct { float x, y, z, w; } V4;
typedef struct {
    float f[13];
    unsigned int mask;
    float g[3];
} P;
extern V4 D_003E7BC8;
extern P D_003E7BD8;
extern float powf(float x, float y);
extern void *memset(void *p, int c, unsigned int n);

void func_1B4E58(int a, int b)
{
    P p;
    P *dst;

    if (b == 0xFFFF) {
        if (a != 0) {
            dst = &D_003E7BD8;
            D_003E7BC8.x = 0.0f;
            D_003E7BC8.y = 0.0f;
            D_003E7BC8.z = 0.0f;
            D_003E7BC8.w = 1.0f;
            memset(&p, 0, sizeof(P));
            p.f[0] = 0.1f;
            p.f[1] = 0.3f;
            p.f[2] = 0.6f;
            p.f[3] = 1.0f;
            p.f[4] = 6.0f;
            p.f[5] = 6.0f;
            p.f[6] = 0.25f;
            p.f[7] = 25.0f;
            p.f[8] = 37.0f;
            p.f[9] = 0.42f;
            p.f[10] = 0.5f;
            p.f[11] = 0.072f;
            p.f[12] = (0.6283185482f * 30.0f / 25.0f);
            p.mask = 0x7F007F00;
            p.g[0] = powf(0.9f, 30.0f * (1.0f / 25));
            p.g[1] = powf(0.95f, 30.0f * (1.0f / 25));
            p.g[2] = powf(0.9f, 30.0f * (1.0f / 25));
            *dst = p;
        }
    }
}
