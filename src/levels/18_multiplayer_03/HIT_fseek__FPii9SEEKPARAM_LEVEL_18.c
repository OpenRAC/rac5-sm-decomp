/* RAC5 role
 * Symbol: HIT_fseek__FPii9SEEKPARAM
 * Name: HIT_fseek
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Moves the position of an open file. Copies the table of three
 *   seek constants to the stack, selects one with the last argument and passes
 *   the file number minus one, the offset and the constant to func_026710.
 *   Returns the value of that call.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fseek__FPii9SEEKPARAM. func_026710 is the routine named
 *   higIoLseek__Fiii and returns the new file position. The loader of the
 *   player archive passes 0 and the third constant to reach the end of the
 *   file.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0F8ED0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0F8ED0 */
typedef struct {
    int i[3];
} L12;

extern L12 D_001CE1D8;
extern int func_026710(int a, int b, int c);

int HIT_fseek__FPii9SEEKPARAM(int p, int q, int index)
{
    L12 local;

    local = D_001CE1D8;
    return func_026710(p - 1, q, local.i[index]);
}
