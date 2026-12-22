/* RAC5 role
 * Symbol: higIoOpenInternal__FPCciUib
 * Name: higIoOpenInternal
 * Kind: recovered
 * Subsystem: File I/O
 * Confidence: high
 * Behavior: Expands a file name to a full path and opens it, trying again while
 *   the disc state asks for it. Records the handle in the table of open files
 *   while that has room for 128 entries. Returns the handle or a negative
 *   error.
 * Evidence: The boot symbol table names this address.
 *   UMD_ExpandFilename__FPcUiPCcb builds the path and higIoClose__Fi uses the
 *   same table and counter.
 * Scope: SCUS_976.15, BOOT 0x01E654F8, one placement
 */

/* USA boot 0x01E654F8, 180 bytes. Only the lower 16 bits of the flags are
 * passed on.
 */
extern int UMD_ExpandFilename__FPcUiPCcb(char *dst, unsigned int size,
                                         const char *src, int flag);
extern int UMD_checkState__Fb(int flag);
extern int ps2fioOpen(const char *path, int flags, unsigned short mode);

extern unsigned int g_nOpenFileHandles;
extern int g_openFiles[];

int higIoOpenInternal__FPCciUib(const char *path, int flags, unsigned int mode,
                                int expand)
{
    char full_path[0x100];
    int handle;

    UMD_ExpandFilename__FPcUiPCcb(full_path, 0x100, path, expand);
    UMD_checkState__Fb(1);
    do {
        handle = ps2fioOpen(full_path, flags, mode);
        if (handle >= 0)
            break;
    } while (UMD_checkState__Fb(1) != 0);

    if (handle >= 0 && g_nOpenFileHandles < 0x80u) {
        g_openFiles[g_nOpenFileHandles] = handle;
        g_nOpenFileHandles++;
    }
    return handle;
}
