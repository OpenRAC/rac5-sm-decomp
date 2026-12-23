/* RAC5 role
 * Symbol: GCSPAR_StreckRegisterParticleSystem__FUi
 * Name: GCSPAR_StreckRegisterParticleSystem
 * Kind: recovered
 * Subsystem: Particles / Streaks
 * Confidence: high
 * Behavior: Registers the streak particle system: builds its description
 *   from the texture flags of the caller, with 32-byte particles and the
 *   update function, and returns the number of the system.
 * Evidence: The boot symbol table names this address. func_01E73E80 is the
 *   update function.
 *   PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v
 *   fills the description and PAR_RegisterSystem__FPC10PAR_System enters it.
 * Scope: SCUS_976.15, BOOT 0x01E74D30, one placement
 */

/* USA boot 0x01E74D30, 92 bytes. */
extern int func_01E73E80(void *vertices, int capacity, void *list, const void *context);
extern int PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    void *, unsigned int, void *, int, int, int, int);
extern unsigned int PAR_RegisterSystem__FPC10PAR_System(void *);

unsigned int GCSPAR_StreckRegisterParticleSystem__FUi(unsigned int arg) {
    char system[0x10];
    unsigned int flags;

    flags = (arg & 0xFFFFFFC3u) | 4u;
    flags &= 0xFFFFFFFCu;
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        system, flags | 1u, func_01E73E80, 0x20, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(system);
}
