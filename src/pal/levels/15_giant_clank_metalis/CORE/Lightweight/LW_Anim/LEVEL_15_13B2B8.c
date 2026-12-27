/* RAC5 role
 * Symbol: func_13B2B8
 * Name: AdvanceAttachedPieces
 * Kind: descriptive
 * Subsystem: Lightweight objects / Animation
 * Confidence: medium
 * Behavior: Updates the node's attached pieces for one frame of 1/25 second.
 * Evidence: UpdateAnimatedPieces calls this wrapper. func_06D640 handles pending piece
 *   changes. This wrapper passes the node with both optional arguments zero.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x13C9B8
 */
extern void func_06D640(float, void *, int, int);

void func_13B2B8(void *value)
{
    func_06D640((1.0f / 25.0f), value, 0, 0);
}
