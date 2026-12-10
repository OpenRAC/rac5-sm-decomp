/* printf 0x01EC7138, 100 body bytes.
 * Measured 10 December 2026: all 100 body bytes are exact after an isolated
 * SN link under pinned -O2 -G0 with the GNU assembler. The store into the
 * standard output stream goes through its byte offset, so the reentrancy
 * pointer is read again after it. Rebuilt tools; unaccepted witness.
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
    struct _FILE *fp;

    *(struct _reent **)((char *)_impure_ptr->_stdout + 0x54) = _impure_ptr;
    return vfprintf(_impure_ptr->_stdout, fmt, ap);
}
