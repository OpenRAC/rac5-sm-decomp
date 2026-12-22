/* RAC5 role
 * Symbol: HIT_fseek__FPii9SEEKPARAM
 * Name: HIT_fseek
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Moves the position of an open file. Copies the table of three
 *   seek constants to the stack, selects one with the last argument and passes
 *   the file number minus one, the offset and the constant to func_029ED0.
 *   Returns the value of that call.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fseek__FPii9SEEKPARAM. func_029ED0 is the routine named
 *   higIoLseek__Fiii and returns the new file position. The loader of the
 *   player archive passes 0 and the third constant to reach the end of the
 *   file.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1202F0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1202F0 */
typedef struct {
    int i[3];
} Triple;

extern Triple D_0022CD18;

int func_029ED0(int a, int b, int c);

int HIT_fseek__FPii9SEEKPARAM(int a, int b, int c)
{
    Triple local = D_0022CD18;

    return func_029ED0(a - 1, b, local.i[c]);
}
