/* RAC5 role
 * Symbol: func_055508
 * Name: NotePlayerGatePass
 * Kind: inferred
 * Subsystem: Skyboard race / Gates
 * Confidence: medium
 * Behavior: Reacts to the player passing a gate, unless func_057DD8 returns
 *   0. Calls func_0573D0 with the player, the state byte at 0x108 and 5, plays
 *   an effect at the player position, starts animation 0x3D of the attached
 *   model and sets two values of D_0018AB78 to about 160 and its byte at 0x1B6
 *   to 3.
 * Evidence: D_00186D40 is the player object of the race and the gate update
 *   calls this function when the current racer passes. func_0573D0 receives
 *   the current state and the new state 5. The meaning of the two stored
 *   values is not known.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x055628
 */

/* LEVEL_22.REL:0x055628 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern char D_00186D40[];
extern char D_0018AB78[];

int func_057DD8(void);
void func_0573D0(void *a0, int a1, int a2);
void func_0D5840(int a0, void *a1);
void func_06F718(void *a0, int a1, int a2, int a3, float f12, float f13);

void func_055508(void)
{
    unsigned char *s0 = (unsigned char *)D_00186D40;
    char *g;
    float k;

    if (func_057DD8() != 0) {
        func_0573D0(s0, s0[0x108], 5);
        func_0D5840(0, s0 + 0x30);
        func_06F718(*(void **)(s0 + 0x59C), 0x3D, 0, 1, 0.125f, 0.0f);
        g = D_0018AB78;
        k = (160.00318908691406f / STEP);
        *(float *)(g + 0x160) = k;
        *(float *)(g + 0x15C) = k;
        g[0x1B6] = 3;
    }
}
