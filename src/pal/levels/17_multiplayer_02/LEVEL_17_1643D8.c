/* RAC5 role
 * Symbol: func_1643D8
 * Name: BeginWeaponModPickup
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Orients the ring around the eligible player, stores the player link and
 *   starts a collection delay of about 18.75 frames.
 * Evidence: func_163AD0 tests both players in order. State 3 of PowerupMod.update counts
 *   this timer down before func_163B68 awards the mod.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x165798
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

void func_0CC2E0(char *a, int b, float c, float d);
void func_164458(char *a);
void func_164080(char *a);

void func_1643D8(char *a0, char *a1)
{
    char *s2;
    float tmp[4];

    s2 = *(char **)(a0 + 0x58);
    func_0CC2E0(s2 + 4, *(int *)(a1 + 0x59C), 4.0f, *(float *)(a1 + 0x368));
    func_164458(a0);
    func_164080(a0);
    *(int *)s2 = (int)a1;
    *(float *)(s2 + 0x58) = (22.50044822692871f / STEP);
    a0[0x45] = 3;
}
