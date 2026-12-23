/* RAC5 role
 * Symbol: func_01EBF790
 * Name: FreeDiscFileSystem
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Releases the cached directory table of the disc and returns 0,
 *   also when there was no table.
 * Evidence: cdvddrvRegisterDevice stores this address in the file system
 *   release slot of the disc driver. The body calls cdvdfsFreeFS and ignores
 *   its result.
 * Scope: SCUS_976.15, BOOT 0x01EBF790, one placement
 */

/* USA boot 0x01EBF790, 32 bytes. */
extern int cdvdfsFreeFS(void);

int func_01EBF790(void)
{
    cdvdfsFreeFS();
    return 0;
}
