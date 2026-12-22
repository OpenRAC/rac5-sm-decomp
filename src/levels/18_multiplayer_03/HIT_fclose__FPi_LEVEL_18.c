/* RAC5 role
 * Symbol: HIT_fclose__FPi
 * Name: HIT_fclose
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Closes an open file: passes the file number minus one to
 *   func_026A78 and returns its result.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fclose__FPi. func_026A78 releases the handle and repeats the close
 *   call while the disc check asks for it; it returns the value of the last
 *   close call.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0F9070; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0F9070 */
extern int func_026A78(int);

int HIT_fclose__FPi(int index)
{
    return func_026A78(index - 1);
}
