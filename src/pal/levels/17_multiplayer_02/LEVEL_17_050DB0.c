/* RAC5 role
 * Symbol: func_050DB0
 * Name: StartPathMotion
 * Kind: descriptive
 * Subsystem: Actor / Collision
 * Confidence: high
 * Behavior: Enters motion mode eight with zero initial strength and a cleared motion
 *   vector. Sets the step values to 0.16 and about 0.032 and tries to locate the nearest
 *   path point.
 * Evidence: SweepActorTouches calls this routine. When FindClosestPathPoint succeeds, the
 *   segment start plus the local distance gives the new path distance.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x050ED8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int func_014438(void *a, void *b, char *c, int *d, float *e, int f, int g);
extern float func_04F5B0(void *a, int b, float c);

void func_050DB0(char *a0, void *a1)
{
    unsigned char buf[16];
    int i;
    float f;
    float add;
    int *q;

    *(int *)(a0 + 0xCC4) = 8;
    *(float *)(a0 + 0xCB8) = 0.16f;
    *(float *)(a0 + 0xCBC) = (0.02222222462296486f * STEP * STEP);
    *(int *)(a0 + 0xCD4) = 0;
    q = (int *)(a0 + 0xC98);
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
    f = *(float *)(a0 + 0xC8C);
    i = *(int *)(a0 + 0xC88);
    if (func_014438(buf, a1, a0 + 0x30, &i, &f, 0, 0) != 0) {
        add = func_04F5B0(a1, i, 0.0f);
        *(float *)(a0 + 0xC8C) = f;
        *(int *)(a0 + 0xC88) = i;
        *(float *)(a0 + 0xC90) = add;
        *(float *)(a0 + 0xC94) = add + f;
    }
}
