/* RAC5 role
 * Symbol: func_01EBF730
 * Name: BuildDiscFileSystem
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Builds the cached directory table of the disc below a path with
 *   room for the given number of entries. Returns 0, or -1050 when the table
 *   exists, there is no memory, the path is missing or the table is full.
 * Evidence: cdvddrvRegisterDevice stores this address in the file system
 *   build slot of the disc driver. The body calls cdvdfsBuildFS and maps its
 *   results -1 to -4 to one error; any other result becomes 0.
 * Scope: SCUS_976.15, BOOT 0x01EBF730, one placement
 */

/* USA boot 0x01EBF730, 92 bytes. */
extern int cdvdfsBuildFS(const char *path, int capacity);

int func_01EBF730(const char *path, int capacity)
{
    switch (cdvdfsBuildFS(path, capacity)) {
    case -4:   /* a table exists */
        return -0x41A;
    case -2:   /* no memory */
        return -0x41A;
    case -3:   /* the path was not found */
        return -0x41A;
    case -1:   /* the table is full */
        return -0x41A;
    default:
        return 0;
    }
}
