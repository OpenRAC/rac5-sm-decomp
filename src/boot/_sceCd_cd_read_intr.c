/* RAC5 role
 * Symbol: _sceCd_cd_read_intr
 * Name: _sceCd_cd_read_intr
 * Kind: recovered
 * Subsystem: CD / Commands
 * Confidence: high
 * Behavior: Runs when a disc read ends. It copies the unaligned first and
 *   last bytes, which the I/O processor returned in a side buffer, to the read
 *   buffer through both the cached and the uncached address, and then runs the
 *   drive callback.
 * Evidence: The boot symbol table names this address. The result block holds
 *   two sizes, two targets and two 64-byte areas; it ends with
 *   _sceCd_cd_callback on sceCdCbfunc_num.
 * Scope: SCUS_976.15, BOOT 0x01EC2568, one placement
 */

/* USA boot 0x01EC2568, 184 bytes. */
struct CdReadTail {
    int head_size;
    int tail_size;
    unsigned char *head_target;
    unsigned char *tail_target;
    unsigned char head[64];
    unsigned char tail[64];
};

extern int sceCdCbfunc_num;
extern void _sceCd_cd_callback(int *function);

void _sceCd_cd_read_intr(struct CdReadTail *argument)
{
    struct CdReadTail *done = (struct CdReadTail *)((unsigned int)argument | 0x20000000);
    unsigned char *cached;
    unsigned char *direct;
    int i;

    if (done->head_size > 0) {
        direct = (unsigned char *)((unsigned int)done->head_target | 0x20000000);
        cached = done->head_target;
        for (i = 0; i < done->head_size; i++)
            cached[i] = direct[i] = done->head[i];
    }
    if (done->tail_size > 0) {
        direct = (unsigned char *)((unsigned int)done->tail_target | 0x20000000);
        cached = done->tail_target;
        for (i = 0; i < done->tail_size; i++)
            cached[i] = direct[i] = done->tail[i];
    }
    _sceCd_cd_callback(&sceCdCbfunc_num);
}
