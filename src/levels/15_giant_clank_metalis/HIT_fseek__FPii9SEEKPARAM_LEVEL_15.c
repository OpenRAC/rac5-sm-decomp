/* RAC5 role
 * Symbol: HIT_fseek__FPii9SEEKPARAM
 * Name: HIT_fseek
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Moves the position of an open file. Copies the table of three
 *   seek constants to the stack, selects one with the last argument and passes
 *   the file number minus one, the offset and the constant to func_022EE0.
 *   Returns the value of that call.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fseek__FPii9SEEKPARAM. func_022EE0 is the routine named
 *   higIoLseek__Fiii and returns the new file position. The loader of the
 *   player archive passes 0 and the third constant to reach the end of the
 *   file.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0DE308, LEVEL_21.REL + 0x0DE308; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0DE308 */
typedef struct {
    float x;
    float y;
    int i;
} Head;

extern Head D_0016C518;
extern int func_022EE0(int a, int b, int c);

int HIT_fseek__FPii9SEEKPARAM(int a, int b, int index)
{
    Head local = D_0016C518;
    int *p = (int *)&local + index;

    return func_022EE0(a - 1, b, *p);
}
