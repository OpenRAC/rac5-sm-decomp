/* USA boot atexit at 0x01EC8318. ProDG 2.95.3 and GNU EE as link
 * 156 of 156 bytes with eight differing words from +0x44.
 * Reopen with the allocator result lifetime, the branch-likely
 * delay-slot store, and the reload of _impure_ptr. No matching credit.
 */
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

extern struct _reent *_impure_ptr;
extern void *malloc(unsigned int n);

int atexit(void (*fn)(void))
{
    struct _atexit *p;
    int slot;
    void (*callback)(void) = fn;
    p = _impure_ptr->_atexit;
    if (p == 0) {
        p = &_impure_ptr->_atexit0;
        _impure_ptr->_atexit = p;
    }
    if (p->_ind >= 32) {
        struct _atexit *next = malloc(sizeof(*p));
        if (next == 0)
            return -1;
        next->_ind = 0;
        next->_next = _impure_ptr->_atexit;
        _impure_ptr->_atexit = next;
        p = next;
    }
    slot = p->_ind;
    p->_fns[slot] = callback;
    p->_ind = slot + 1;
    return 0;
}
