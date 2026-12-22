/* RAC5 role
 * Symbol: HIT_fclose__FPi
 * Name: HIT_fclose
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Closes an open file: passes the file number minus one to
 *   func_0274C8 and returns its result.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fclose__FPi. func_0274C8 releases the handle and repeats the close
 *   call while the disc check asks for it; it returns the value of the last
 *   close call.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0FA838; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0FA838 */
extern int func_0274C8(int);

int HIT_fclose__FPi(int index)
{
    return func_0274C8(index - 1);
}
