/* RAC5 role
 * Symbol: atexit
 * Name: atexit
 * Kind: recovered
 * Subsystem: C library / Program exit
 * Confidence: high
 * Behavior: Stores the given function pointer in the next free slot of the
 *   current reentrancy record's exit list. When the 32-slot block is full it
 *   allocates a new 136-byte block with malloc and links it in front of the
 *   list. Returns 0, or -1 when the allocation fails.
 * Evidence: The boot symbol table names the function, and it calls malloc
 *   and updates the count and slot array reached through _impure_ptr. The
 *   order in which exit runs the slots is not visible here.
 * Scope: SCUS_976.15, BOOT 0x01EC8318, one placement
 */

/* USA boot 0x01EC8318, 156 bytes. */
struct _atexit {
    struct _atexit *_next;        /* 0x00 */
    int _ind;                     /* 0x04 */
    void (*_fns[32])(void);       /* 0x08 */
};

struct _reent {
    unsigned char pad_0[0x148];
    struct _atexit *_atexit;      /* 0x148 */
    struct _atexit _atexit0;      /* 0x14C */
};

/* The current reentrancy record; a one-member object, so that every store reloads it. */
extern struct { struct _reent *value; } _impure_ptr;
extern void *malloc(unsigned int n);

int atexit(void (*fn)(void))
{
    struct _atexit *p;

    if ((p = _impure_ptr.value->_atexit) == 0)
        _impure_ptr.value->_atexit = p = &_impure_ptr.value->_atexit0;
    if (p->_ind >= 32) {
        if ((p = malloc(sizeof *p)) == 0)
            return -1;
        p->_ind = 0;
        p->_next = _impure_ptr.value->_atexit;
        _impure_ptr.value->_atexit = p;
    }
    p->_fns[p->_ind++] = fn;
    return 0;
}
