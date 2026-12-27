/* RAC5 role
 * Symbol: func_162AD0
 * Name: BeginHealthPickup
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Attaches the pickup effect to the selected player and starts state 3 with
 *   about 18.75 frames remaining.
 * Evidence: func_162FC8 chooses the first eligible player. OrientRingElements uses that
 *   player's data and PowerupHealth.update counts down through func_162A50.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x163E90
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern void func_0CC2E0(unsigned char *a, int b, float c, float d);
extern void func_162B58(unsigned char *o);
extern void func_162758(unsigned char *o);

void func_162AD0(unsigned char *a0, unsigned char *a1)
{
    unsigned char *s3;
    unsigned char *s2;
    float tmp[4];

    s3 = *(unsigned char **)(a0 + 0x58);
    s2 = *(unsigned char **)(a0 + 0x54);
    func_0CC2E0(s3 + 0x28, *(int *)(a1 + 0x59C), 4.0f, *(float *)(a1 + 0x368));
    func_162B58(a0);
    func_162758(a0);
    *(float *)(s2 + 0x18) = (22.50044822692871f / STEP);
    *(unsigned int *)s3 = (unsigned int)a1;
    a0[0x45] = 3;
}
