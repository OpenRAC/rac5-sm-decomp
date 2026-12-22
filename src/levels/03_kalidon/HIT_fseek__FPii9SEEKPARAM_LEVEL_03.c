/* RAC5 role
 * Symbol: HIT_fseek__FPii9SEEKPARAM
 * Name: HIT_fseek
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Moves the position of an open file. Copies the table of three
 *   seek constants to the stack, selects one with the last argument and passes
 *   the file number minus one, the offset and the constant to func_029500.
 *   Returns the value of that call.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fseek__FPii9SEEKPARAM. func_029500 is the routine named
 *   higIoLseek__Fiii and returns the new file position. The loader of the
 *   player archive passes 0 and the third constant to reach the end of the
 *   file.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x118118; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x118118 */
typedef struct {
    float x;
    float y;
    int z;
} Sample;

typedef union {
    Sample sample;
    int words[3];
} Slot;

extern Sample D_00230C98;
extern int func_029500(int a0, int a1, int a2);

int HIT_fseek__FPii9SEEKPARAM(int a0, int a1, int a2)
{
    Slot s;

    s.sample = D_00230C98;
    return func_029500(a0 - 1, a1, s.words[a2]);
}
