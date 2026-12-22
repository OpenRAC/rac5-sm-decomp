/* RAC5 role
 * Symbol: SND_StopATRACInstance__FP13ATRACInstance
 * Name: SND_StopATRACInstance
 * Kind: recovered
 * Subsystem: Sound / Streamed music
 * Confidence: high
 * Behavior: Sets the stop-request byte of a streamed-music instance.
 * Evidence: The boot symbol table names this address. func_1E92E60 clears the
 *   same byte when the stream has ended.
 * Scope: SCUS_976.15, BOOT 0x01E92AA0, one placement
 */

/* USA boot 0x01E92AA0, 12 bytes. Only the field written here is named. */
typedef struct {
    char _pad00[0x7A];
    unsigned char field7A;
    char _pad7B;
} ATRACInstance;

void SND_StopATRACInstance__FP13ATRACInstance(ATRACInstance *instance)
{
    instance->field7A = 1;
}
