/* RAC5 role
 * Symbol: func_01EC71A0
 * Name: FlushStream
 * Kind: descriptive
 * Subsystem: C library / Input and output
 * Confidence: high
 * Behavior: Flushes one stream and returns the result of the flush.
 * Evidence: __srefill passes this body to _fwalk before it reads from a
 *   stream without full buffering, so that waiting output appears first. It
 *   calls fflush.
 * Scope: SCUS_976.15, BOOT 0x01EC71A0, one placement
 */

/* USA boot 0x01EC71A0, 28 bytes. */
typedef struct _FILE FILE;

extern int fflush(FILE *fp);

int func_01EC71A0(FILE *fp)
{
    return fflush(fp);
}
