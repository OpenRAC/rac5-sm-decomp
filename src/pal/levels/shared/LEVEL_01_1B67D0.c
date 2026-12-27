/* RAC5 role
 * Symbol: func_1B67D0
 * Name: AdvanceSwarmSlot
 * Kind: descriptive
 * Subsystem: Enemies / Swarm
 * Confidence: high
 * Behavior: Increments the timer and waits until it exceeds 10. Advances one slot and
 *   clears the timer only if the current slot is occupied.
 * Evidence: The swarm manager calls this in states three and four. The unsigned index
 *   check admits slots zero through four. An empty slot leaves the elapsed time intact.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x1B7C80
 */
typedef struct { char pad_00[0x68]; int i_68; char pad_6C[0x10]; int i_7C; } Sub;
typedef struct { char pad_00[0x58]; Sub *p_58; char pad_5C[0x14]; float f_70; } Obj;
void func_1B67D0(Obj *a0)
{
    Sub *s = a0->p_58;
    float t = a0->f_70 + 1.0f;
    int i;
    int *slot;

    a0->f_70 = t;
    if (!(t > 10.0f))
        return;
    i = s->i_7C;
    if ((unsigned)i >= 5)
        return;
    slot = (int *)((char *)s + i * 4);
    if (slot[0x1A] == 0)
        return;
    s->i_7C = i + 1;
    a0->f_70 = 0.0f;
}
