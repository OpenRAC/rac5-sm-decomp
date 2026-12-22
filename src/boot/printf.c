/* RAC5 role
 * Symbol: printf
 * Name: printf
 * Kind: recovered
 * Subsystem: C library / Formatted output
 * Confidence: high
 * Behavior: Formats its arguments to the standard output stream and returns the
 *   number of characters. Points the stream at the current library state
 *   first.
 * Evidence: The boot symbol table names this address. vfprintf does the work
 *   with the saved argument registers.
 * Scope: SCUS_976.15, BOOT 0x01EC7138, one placement
 */

/* USA boot 0x01EC7138, 100 bytes. The argument area starts 0x38 bytes below
 * the frame top, as in the accepted src/boot/kprintf.c. The structures follow
 * src/boot/sprintf.c.
 */
struct _reent;
struct _FILE {
    unsigned char pad_0[0x54];
    struct _reent *_data;         /* 0x54 */
};

struct _reent {
    unsigned char pad_0[8];
    struct _FILE *_stdout;        /* 0x08 */
};

extern struct _reent *_impure_ptr;
extern int vfprintf(struct _FILE *fp, const char *fmt, void *ap);

int printf(const char *fmt, ...)
{
    char *ap = (char *)__builtin_next_arg(fmt) - 0x38;

    *(struct _reent **)((char *)_impure_ptr->_stdout + 0x54) = _impure_ptr;
    return vfprintf(_impure_ptr->_stdout, fmt, ap);
}
