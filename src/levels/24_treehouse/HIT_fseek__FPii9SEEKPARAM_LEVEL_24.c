/* RAC5 role
 * Symbol: HIT_fseek__FPii9SEEKPARAM
 * Name: HIT_fseek
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Moves the position of an open file. Copies the table of three
 *   seek constants to the stack, selects one with the last argument and passes
 *   the file number minus one, the offset and the constant to func_026C48.
 *   Returns the value of that call.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fseek__FPii9SEEKPARAM. func_026C48 is the routine named
 *   higIoLseek__Fiii and returns the new file position. The loader of the
 *   player archive passes 0 and the third constant to reach the end of the
 *   file.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x110210; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x110210 */
typedef struct {
    float x;
    float y;
    int z;
} Sample;

typedef union {
    Sample sample;
    int words[3];
} Slot;

extern Sample D_001E8B18;
extern int func_026C48(int a0, int a1, int a2);

int HIT_fseek__FPii9SEEKPARAM(int a0, int a1, int a2)
{
    Slot s;

    s.sample = D_001E8B18;
    return func_026C48(a0 - 1, a1, s.words[a2]);
}
