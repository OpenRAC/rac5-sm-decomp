/* RAC5 role
 * Symbol: func_11D350
 * Name: ReadFileAsync
 * Kind: descriptive
 * Subsystem: Loading / Asynchronous files
 * Confidence: high
 * Behavior: Starts an asynchronous read from an open file into a buffer. The
 *   handle is looked up first; with a valid file it starts the read and sets
 *   the state of the handle to 2 and returns 1. When the read cannot start the
 *   state becomes 4, and the result is 0 as for an unknown handle.
 * Evidence: func_11D298 finds the record of a handle and func_029A70
 *   forwards to asyncPs2fioRead with the file, the buffer and the size.
 *   Callers such as the loader of the planet screen wait until the state is 3
 *   before they read on.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x11D350; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x11D350 */
extern int *func_11D298(unsigned int value);
extern int func_029A70(int, unsigned int, unsigned int);

int func_11D350(unsigned int value, unsigned int second, unsigned int third)
{
    int *record = func_11D298(value);
    if (record != 0 && record[0] != 0) {
        if (func_029A70(record[0] - 1, second, third) == 0) {
            record[1] = 2;
            return 1;
        }
        record[1] = 4;
    }
    return 0;
}
