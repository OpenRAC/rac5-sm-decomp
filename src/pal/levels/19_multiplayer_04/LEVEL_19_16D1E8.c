/* RAC5 role
 * Symbol: func_16D1E8
 * Name: BeginHealthPickup
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Attaches the pickup effect to the selected player and starts state 3 with
 *   about 18.75 frames remaining.
 * Evidence: func_16D6E0 chooses the first eligible player. OrientRingElements uses that
 *   player's data and PowerupHealth.update counts down through func_16D168.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x16E598
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern void func_0CC8E8(unsigned char *a, int b, float c, float d);
extern void func_16D270(unsigned char *o);
extern void func_16CE70(unsigned char *o);

void func_16D1E8(unsigned char *a0, unsigned char *a1)
{
    unsigned char *s3;
    unsigned char *s2;
    float tmp[4];

    s3 = *(unsigned char **)(a0 + 0x58);
    s2 = *(unsigned char **)(a0 + 0x54);
    func_0CC8E8(s3 + 0x28, *(int *)(a1 + 0x59C), 4.0f, *(float *)(a1 + 0x368));
    func_16D270(a0);
    func_16CE70(a0);
    *(float *)(s2 + 0x18) = (22.50044822692871f / STEP);
    *(unsigned int *)s3 = (unsigned int)a1;
    a0[0x45] = 3;
}
