/* RAC5 role
 * Symbol: HIT_fseek__FPii9SEEKPARAM
 * Name: HIT_fseek
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Moves the position of an open file. Copies the table of three
 *   seek constants to the stack, selects one with the last argument and passes
 *   the file number minus one, the offset and the constant to func_029A48.
 *   Returns the value of that call.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fseek__FPii9SEEKPARAM. func_029A48 is the routine named
 *   higIoLseek__Fiii and returns the new file position. The loader of the
 *   player archive passes 0 and the third constant to reach the end of the
 *   file.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x11CFF8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x11CFF8 */
typedef union {
    float f[3];
    int i[3];
} Vec3;

extern Vec3 D_22CA98;
extern int func_029A48(int first, float *second, int third);

int HIT_fseek__FPii9SEEKPARAM(int index, float *second, int slot)
{
    Vec3 tmp = D_22CA98;

    return func_029A48(index - 1, second, tmp.i[slot]);
}
