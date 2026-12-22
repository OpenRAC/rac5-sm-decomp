/* RAC5 role
 * Symbol: HIT_fclose__FPi
 * Name: HIT_fclose
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Closes an open file: passes the file number minus one to
 *   func_027070 and returns its result.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fclose__FPi. func_027070 releases the handle and repeats the close
 *   call while the disc check asks for it; it returns the value of the last
 *   close call.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0FAA60; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0FAA60 */
extern int func_027070(int);

int HIT_fclose__FPi(int index)
{
    return func_027070(index - 1);
}
