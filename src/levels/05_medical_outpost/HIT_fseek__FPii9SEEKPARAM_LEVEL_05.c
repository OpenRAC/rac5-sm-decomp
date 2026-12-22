/* RAC5 role
 * Symbol: HIT_fseek__FPii9SEEKPARAM
 * Name: HIT_fseek
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Moves the position of an open file. Copies the table of three
 *   seek constants to the stack, selects one with the last argument and passes
 *   the file number minus one, the offset and the constant to func_028380.
 *   Returns the value of that call.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fseek__FPii9SEEKPARAM. func_028380 is the routine named
 *   higIoLseek__Fiii and returns the new file position. The loader of the
 *   player archive passes 0 and the third constant to reach the end of the
 *   file.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x115FC8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x115FC8 */
typedef struct {
    int i[3];
} Triple;

extern Triple D_00206C98;

int func_028380(int a, int b, int c);

int HIT_fseek__FPii9SEEKPARAM(int a, int b, int c)
{
    Triple local = D_00206C98;

    return func_028380(a - 1, b, local.i[c]);
}
