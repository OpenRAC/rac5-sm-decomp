/* RAC5 role
 * Symbol: HIT_fread__FPvUiUiPi
 * Name: HIT_fread
 * Kind: recovered
 * Subsystem: File I/O / HIT
 * Confidence: high
 * Behavior: Reads a number of items of a given size from an open HIT file
 *   into a buffer. It clears the error and end flags of the file slot, sets
 *   the error flag and returns 0 when the read fails, sets the end flag and
 *   returns the number of complete items when the read is short, and otherwise
 *   returns the requested count. A handle outside 1 to 32 returns 0.
 * Evidence: higIoRead__FiPvUi performs the read, D_01F7E618 and g_hitBinMode
 *   are per-slot byte flags indexed by the handle minus one. The boot symbol
 *   table names this address and its parameter types.
 * Scope: SCUS_976.15, BOOT 0x01E8C858, one placement
 */

/* USA boot 0x01E8C858, 212 bytes. */
extern unsigned char D_01F7E618[];
extern unsigned char g_hitBinMode[];
extern int higIoRead__FiPvUi(int slot, void *dst, unsigned int size);

int HIT_fread__FPvUiUiPi(void *dst, unsigned int n, unsigned int m,
                       int handle) {
    unsigned int slot = (unsigned int)handle - 1u;
    int size;
    int r;

    if (slot >= 0x20)
        return 0;
    size = n * m;
    D_01F7E618[slot] = 0;
    g_hitBinMode[slot] = 0;
    r = higIoRead__FiPvUi(slot, dst, size);
    if (r < 0) {
        D_01F7E618[slot] = 1;
        return 0;
    }
    if (((int)((unsigned int)r + 0x7FFu) & -0x800) < size) {
        g_hitBinMode[slot] = 1;
        return (unsigned int)r / n;
    }
    return m;
}
