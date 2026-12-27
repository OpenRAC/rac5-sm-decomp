/* RAC5 role
 * Symbol: func_20F898
 * Name: AdvanceAttachedPieces
 * Kind: descriptive
 * Subsystem: Lightweight objects / Animation
 * Confidence: medium
 * Behavior: Updates the node's attached pieces for one frame of 1/25 second.
 * Evidence: UpdateAnimatedPieces calls this wrapper. func_0910C8 handles pending piece
 *   changes. This wrapper passes the node with both optional arguments zero.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x210E08
 */
extern void func_0910C8(float, void *, int, int);

void func_20F898(void *value)
{
    func_0910C8((1.0f / 25.0f), value, 0, 0);
}
