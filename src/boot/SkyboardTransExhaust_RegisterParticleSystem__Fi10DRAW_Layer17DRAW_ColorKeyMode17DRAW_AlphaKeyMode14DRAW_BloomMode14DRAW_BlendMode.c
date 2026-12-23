/* RAC5 role
 * Symbol: SkyboardTransExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode
 * Name: SkyboardTransExhaust_RegisterParticleSystem
 * Kind: recovered
 * Subsystem: Particles / Exhaust
 * Confidence: high
 * Behavior: Describes the particle system of the skyboard transition exhaust
 *   and registers it. The description holds the drawing layer, the color key,
 *   alpha key, bloom and blend modes, the particle size and the update
 *   function. Returns the number of the system.
 * Evidence: The boot symbol table names this address. func_01E72D48 is the
 *   update function; its particles have 64 bytes.
 *   PAR_RegisterSystem__FPC10PAR_System enters the description. The shared
 *   header does the same work for the three exhaust systems.
 * Scope: SCUS_976.15, BOOT 0x01E73DB8, one placement
 */

/* USA boot 0x01E73DB8, 112 bytes. */
#include "exhaust_particle_system_layout.h" /* sha256: da3b74c03907d70f1d8e106019790ea5900fafcbb12701a314ce6afe0874fcf6 */

extern int func_01E72D48(void *, int, const struct PAR_Group *,
                      const struct PAR_UpdateAndTesselateContext *);

#define EXHAUST_UPDATE func_01E72D48
#define EXHAUST_STRIDE 0x40

int SkyboardTransExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int count, int layer, int color_key, int alpha_key, int bloom, int blend)
{
    #include "exhaust_particle_registration.h" /* sha256: e1215f43a48d6ced0689140b8c861d11abb88e3d11c47ee67ca9fa37af08441e */
}
