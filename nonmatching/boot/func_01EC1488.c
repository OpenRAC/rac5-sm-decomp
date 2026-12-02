/*
 * USA boot SCUS_976.15 func_01EC1488 at 0x01EC1488.
 * Pinned prodg2953 compiler and GNU assembler. The isolated SN link
 * reproduces all 64 body bytes.
 * Append the partition size and filesystem suffix to the caller's writable
 * path. The original variadic call supplies the path and flags only. The mode
 * word consumed by sceOpen requires review.
 */

extern void func_01EC1338(char *path, unsigned int size);
extern char *strcat(char *destination, const char *suffix);
extern int sceOpen(const unsigned char *path, int flags, ...);
extern const char D_01F262F8[];

int func_01EC1488(char *path, unsigned int size)
{
    func_01EC1338(path, size);
    strcat(path, D_01F262F8);
    /* This call site supplies only the path and flags. */
    return sceOpen((const unsigned char *)path, 0x203);
}
