/* RAC5 role
 * Symbol: func_01EC1488
 * Name: OpenSizedPartition
 * Kind: descriptive
 * Subsystem: Hard disk / Partitions
 * Confidence: high
 * Behavior: Appends the size suffix and the file system type to a partition
 *   path and opens it with create access. Returns the descriptor or a negative
 *   error.
 * Evidence: hddsvcCreatePartition calls this body three times. func_01EC1338
 *   appends the size suffix and D_01F262F8 is the type suffix. The mode word
 *   that sceOpen reads is not passed, as in the original.
 * Scope: SCUS_976.15, BOOT 0x01EC1488, one placement
 */

/* USA boot 0x01EC1488, 64 bytes. The path buffer belongs to the caller. */
extern void func_01EC1338(char *path, unsigned int size);
extern char *strcat(char *destination, const char *suffix);
extern int sceOpen(const unsigned char *path, int flags, ...);
extern const char D_01F262F8[];

int func_01EC1488(char *path, unsigned int size)
{
    func_01EC1338(path, size);
    strcat(path, D_01F262F8);
    return sceOpen((const unsigned char *)path, 0x203);
}
