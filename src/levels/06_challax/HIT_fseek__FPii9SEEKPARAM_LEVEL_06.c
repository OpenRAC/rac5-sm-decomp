/* RAC5 role
 * Symbol: HIT_fseek__FPii9SEEKPARAM
 * Name: HIT_fseek
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Moves the position of an open file. Copies the table of three
 *   seek constants to the stack, selects one with the last argument and passes
 *   the file number minus one, the offset and the constant to func_027AF0.
 *   Returns the value of that call.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fseek__FPii9SEEKPARAM. func_027AF0 is the routine named
 *   higIoLseek__Fiii and returns the new file position. The loader of the
 *   player archive passes 0 and the third constant to reach the end of the
 *   file.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x110578; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x110578 */
typedef struct {
    int i[3];
} Row;

extern Row D_00206C18;

int func_027AF0(int count, int spawn, int entry);

int HIT_fseek__FPii9SEEKPARAM(int count, int spawn, int index)
{
    Row row = D_00206C18;

    return func_027AF0(count - 1, spawn, row.i[index]);
}
