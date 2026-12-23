/* RAC5 role
 * Symbol: func_01EC0EA8
 * Name: ReadHostDirectory
 * Kind: descriptive
 * Subsystem: Host / Device operations
 * Confidence: high
 * Behavior: Reads up to the given number of entries of an open host
 *   directory into an array. Returns the number read, less at the end of the
 *   directory, or a negative error.
 * Evidence: hostdrvRegisterDevice stores this address in the directory read
 *   slot of the host driver. The body calls sceDread once per entry. Each
 *   entry takes 324 bytes, the status words and a name.
 * Scope: SCUS_976.15, BOOT 0x01EC0EA8, one placement
 */

/* USA boot 0x01EC0EA8, 120 bytes. */
typedef struct {
    unsigned char status[64];
    char name[260];
} DirectoryEntry;

extern int sceDread(int fd, void *buf);

int func_01EC0EA8(int fd, void *entries, int count)
{
    DirectoryEntry *out = entries;
    int index;
    int result;

    for (index = 0; index < count; index++) {
        result = sceDread(fd, out);
        if (result < 0)
            return result;
        out++;
        if (result == 0)
            break;
    }
    return index;
}
