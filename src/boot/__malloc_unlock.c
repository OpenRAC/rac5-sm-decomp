/* RAC5 role
 * Symbol: __malloc_unlock
 * Name: __malloc_unlock
 * Kind: recovered
 * Subsystem: C library / Memory
 * Confidence: high
 * Behavior: Leaves the memory allocator: lowers the lock count and, when it
 *   reaches zero, clears the owner and signals the semaphore. The argument is
 *   not read.
 * Evidence: The boot symbol table names this address. __malloc_lock raises
 *   the same count and stores the owner thread. free, malloc and _malloc_r
 *   pass their reentrancy record.
 * Scope: SCUS_976.15, BOOT 0x01EC8838, one placement
 */

/* USA boot 0x01EC8838, 64 bytes. */
extern int __malloc_lock_count;   /* 0x01EFEA94 */
extern int __malloc_owner;        /* 0x01EFEA90 */
extern int __malloc_sema;         /* 0x01EFF018 */

extern int SignalSema(int sema);

void __malloc_unlock(void *reent) {
    if (--__malloc_lock_count == 0) {
        __malloc_owner = -1;
        SignalSema(__malloc_sema);
    }
}
