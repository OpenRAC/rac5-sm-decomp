/* USA BOOT 0x01E97540. Reconstructed from the handler lookup called
 * by func_1E97900. Isolated SN link produces 208 of 216 expected bytes,
 * with 16 differing words including the size gap, starting at offset zero.
 * Revisit the sentinel type and table pointer lifetime with caller evidence.
 * sdk991111 -O2 -G0, GNU assembler. Provisional, no matching credit.
 */
/* Boot handler table lookup. The table contains contiguous 12-byte ranges;
   nested ranges select the narrowest applicable entry. */
struct HandlerRange {
    void *first;
    void *limit;
    void *handler;
};

void *func_1E97540(void *pc, void *table)
{
    const struct HandlerRange *ranges = table;
    int best = -1;
    int index = 0;
    void *sentinel = (void *)-1;

    if (ranges == 0)
        return 0;

    for (; ranges[index].first != sentinel; ++index) {
        if (ranges[index].first <= pc && pc < ranges[index].limit) {
            if (best == -1 ||
                (ranges[best].limit >= ranges[index].limit &&
                 ranges[best].first <= ranges[index].first))
                best = index;
        } else if (best >= 0 && pc < ranges[index].first) {
            break;
        }
    }

    if (best == -1)
        return 0;
    return ranges[best].handler;
}
