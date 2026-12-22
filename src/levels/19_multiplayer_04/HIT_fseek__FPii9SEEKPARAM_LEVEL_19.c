/* RAC5 role
 * Symbol: HIT_fseek__FPii9SEEKPARAM
 * Name: HIT_fseek
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Moves the position of an open file. Copies the table of three
 *   seek constants to the stack, selects one with the last argument and passes
 *   the file number minus one, the offset and the constant to func_026D08.
 *   Returns the value of that call.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fseek__FPii9SEEKPARAM. func_026D08 is the routine named
 *   higIoLseek__Fiii and returns the new file position. The loader of the
 *   player archive passes 0 and the third constant to reach the end of the
 *   file.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0FA8C0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0FA8C0 */
union Vec {
    float f[3];
    int i[3];
};

struct Global {
    union Vec pos;
};

extern struct Global D_001CDE58;
extern int func_026D08(int, int, int);

int HIT_fseek__FPii9SEEKPARAM(int count, int flags, int index)
{
    union Vec v;

    v = D_001CDE58.pos;
    return func_026D08(count - 1, flags, v.i[index]);
}
