/* RAC5 role
 * Symbol: func_00A8C8
 * Name: SetRenderTargetTexture
 * Kind: descriptive
 * Subsystem: Graphics / Texture manager
 * Confidence: medium
 * Behavior: Makes a render target the current texture, with or without its
 *   alpha, and marks the last texture of the texture manager as unknown, so
 *   that the next texture is always set.
 * Evidence: func_007C10 sends the texture registers for the target, and
 *   func_007BF8 stores the value 0xBEBEBEBE in g_TEXMGR_LastTex. The two
 *   arguments stay in their registers for the first call.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x00A8C8; 21 complete USA placements
 *   share this behavior
 */

/* FRONTEND.REL:0x00A8C8 */
void func_007C10(void *target, int use_alpha);
void func_007BF8(void);

void func_00A8C8(void *target, int use_alpha)
{
    func_007C10(target, use_alpha);
    func_007BF8();
}
