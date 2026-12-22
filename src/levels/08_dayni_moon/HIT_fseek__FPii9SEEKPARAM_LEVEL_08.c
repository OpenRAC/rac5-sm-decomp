/* RAC5 role
 * Symbol: HIT_fseek__FPii9SEEKPARAM
 * Name: HIT_fseek
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Moves the position of an open file. Copies the table of three
 *   seek constants to the stack, selects one with the last argument and passes
 *   the file number minus one, the offset and the constant to func_029C80.
 *   Returns the value of that call.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fseek__FPii9SEEKPARAM. func_029C80 is the routine named
 *   higIoLseek__Fiii and returns the new file position. The loader of the
 *   player archive passes 0 and the third constant to reach the end of the
 *   file.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x12A748; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x12A748 */
typedef struct {
    int v[3];
} Tri;

extern Tri D_261A18;
extern int func_029C80(int id, int kind, int value);

int HIT_fseek__FPii9SEEKPARAM(int id, int kind, int index)
{
    Tri t = D_261A18;
    return func_029C80(id - 1, kind, t.v[index]);
}
