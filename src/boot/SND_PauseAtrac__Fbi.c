/* RAC5 role
 * Symbol: SND_PauseAtrac__Fbi
 * Name: SND_PauseAtrac
 * Kind: recovered
 * Subsystem: Sound / Streamed music
 * Confidence: high
 * Behavior: Takes the pause lock when it is free and refuses with 0 when
 *   another caller holds it. Unpausing releases the lock again. Sets or clears
 *   the paused byte of both streamed-music instances that are playing and
 *   returns 1.
 * Evidence: The boot symbol table names this address. atrac_pause_lock_id holds
 *   the owner id or a negative value, and
 *   SND_IsATRACPlaying__FP13ATRACInstance selects the instances.
 * Scope: SCUS_976.15, BOOT 0x01E92910, one placement
 */

/* USA boot 0x01E92910, 168 bytes. The first parameter is a C++ bool in the
 * mangled name.
 */
typedef struct {
    unsigned char bytes[0x79];
    unsigned char paused;
    unsigned char tail[2];
} ATRACInstance;

extern int atrac_pause_lock_id;
extern ATRACInstance g_AtracInstances[];
extern int SND_IsATRACPlaying__FP13ATRACInstance(ATRACInstance *instance);

int SND_PauseAtrac__Fbi(int pause, int id)
{
    ATRACInstance *instance;
    ATRACInstance *end;

    if (atrac_pause_lock_id < 0)
        atrac_pause_lock_id = id;
    else if (atrac_pause_lock_id != id)
        return 0;
    if (!pause)
        atrac_pause_lock_id = -1;
    instance = g_AtracInstances;
    end = instance + 2;
    do {
        if (SND_IsATRACPlaying__FP13ATRACInstance(instance)) {
            if (pause)
                instance->paused = 1;
            else
                instance->paused = 0;
        }
        instance++;
    } while (instance < end);
    return 1;
}
