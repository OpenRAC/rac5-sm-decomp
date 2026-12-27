/* RAC5 role
 * Symbol: func_02F930
 * Name: CheckActorActivation
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Accept an actor definition with no linked target or with a target of type 2.
 *   Set the definition's two status bytes to one and zero on success.
 * Evidence: ActivateCrab stops before installing the update handler if this check fails.
 *   TMRobotHeadB_Start also references it. The target class is unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x02FA40
 */
int func_02F930(unsigned char *object, void *owner)
{
    unsigned char *target = *(unsigned char **)(object + 0x14);
    if (target != 0 && *(unsigned short *)(target + 0x14) != 2)
        return 0;
    object[0x29] = 0;
    object[0x28] = 1;
    return 1;
}
