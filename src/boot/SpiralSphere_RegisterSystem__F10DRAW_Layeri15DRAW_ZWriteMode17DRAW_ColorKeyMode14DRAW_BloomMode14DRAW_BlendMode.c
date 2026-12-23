/* RAC5 role
 * Symbol: SpiralSphere_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode
 * Name: SpiralSphere_RegisterSystem
 * Kind: recovered
 * Subsystem: Effects / Trails
 * Confidence: high
 * Behavior: Registers the particle system of the spiral sphere trail. Packs
 *   the drawing layer, the texture and the depth write, color key, bloom and
 *   blend modes into the flag word of the description, with 20-byte particles.
 * Evidence: The boot symbol table names this address. func_01E75698 is the
 *   update function.
 *   PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v
 *   fills the description and PAR_RegisterSystem__FPC10PAR_System enters it.
 * Scope: SCUS_976.15, BOOT 0x01E761F8, one placement
 */

/* USA boot 0x01E761F8, 112 bytes. */
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(unsigned int *record, unsigned int first, unsigned int second, int third, int fourth, int fifth, unsigned int sixth);
extern void PAR_RegisterSystem__FPC10PAR_System(void *buf);
extern int func_01E75698(void *vertices, int room, void *trail, void *view);

void SpiralSphere_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(unsigned int p0, unsigned int p1, unsigned int p2, unsigned int p3, unsigned int p4, unsigned int p5)
{
    unsigned int buf[4];
    unsigned int flags;
    unsigned int t;

    flags = p0 << 27;
    flags |= p1 << 16;
    flags |= p2 << 15;
    flags |= p3 << 14;
    t = (p4 << 10) | 0x3000;
    flags |= t;
    flags |= p5 << 6;
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(buf, flags | 0x21, (unsigned int)func_01E75698, 20, 0, -1, 0);
    PAR_RegisterSystem__FPC10PAR_System(buf);
}
