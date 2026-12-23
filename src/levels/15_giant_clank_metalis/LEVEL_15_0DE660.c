/* RAC5 role
 * Symbol: func_0DE660
 * Name: ReadFileAsync
 * Kind: descriptive
 * Subsystem: Loading / Asynchronous files
 * Confidence: high
 * Behavior: Starts an asynchronous read from an open file into a buffer. The
 *   handle is looked up first; with a valid file it starts the read and sets
 *   the state of the handle to 2 and returns 1. When the read cannot start the
 *   state becomes 4, and the result is 0 as for an unknown handle.
 * Evidence: func_0DE5A8 finds the record of a handle and func_022F08
 *   forwards to asyncPs2fioRead with the file, the buffer and the size.
 *   Callers such as the loader of the planet screen wait until the state is 3
 *   before they read on.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0DE660, LEVEL_21.REL + 0x0DE660; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0DE660 */
extern int *func_0DE5A8(unsigned int value);
extern int func_022F08(int, unsigned int, unsigned int);

int func_0DE660(unsigned int value, unsigned int second, unsigned int third)
{
    int *record = func_0DE5A8(value);
    if (record != 0 && record[0] != 0) {
        if (func_022F08(record[0] - 1, second, third) == 0) {
            record[1] = 2;
            return 1;
        }
        record[1] = 4;
    }
    return 0;
}
