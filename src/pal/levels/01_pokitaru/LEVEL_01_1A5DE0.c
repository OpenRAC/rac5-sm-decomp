/* RAC5 role
 * Symbol: func_1A5DE0
 * Name: StartBushShake
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Switches the bush to state one, chooses a random value between one and two
 *   and resets the shake progression. Stores the value divided by 25 as the step and
 *   starts the factor at one.
 * Evidence: func_1A5AF8 updates ShakeyBush. The same random draw sets both the object
 *   timer and the step in its linked record.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x1A7288
 */
extern int rand(void);

void func_1A5DE0(unsigned char *a0)
{
    unsigned char *s1;
    int r;

    s1 = *(unsigned char **)(a0 + 0x54);
    a0[0x45] = 1;
    r = rand();
    *(float *)(a0 + 0x70) = (float)r * 4.6566128730773926e-10f + 1.0f;
    *(unsigned int *)(s1 + 0x50) = 0;
    *(float *)(s1 + 0x54) = *(float *)(a0 + 0x70) / 25.0f;
    *(float *)(s1 + 0x58) = 1.0f;
}
