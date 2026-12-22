/* RAC5 role
 * Symbol: HIT_fseek__FPii9SEEKPARAM
 * Name: HIT_fseek
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Moves the position of an open file. Copies the table of three
 *   seek constants to the stack, selects one with the last argument and passes
 *   the file number minus one, the offset and the constant to func_026AE0.
 *   Returns the value of that call.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fseek__FPii9SEEKPARAM. func_026AE0 is the routine named
 *   higIoLseek__Fiii and returns the new file position. The loader of the
 *   player archive passes 0 and the third constant to reach the end of the
 *   file.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0F9CA8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0F9CA8 */
typedef struct {
    float f[2];
    int i;
} Rec;

typedef union {
    Rec rec;
    int word[3];
} Slot;

extern Rec D_001C00D8;

int func_026AE0(int a, int b, int c);

int HIT_fseek__FPii9SEEKPARAM(int a, int b, int index)
{
    Slot slot;

    slot.rec = D_001C00D8;
    return func_026AE0(a - 1, b, slot.word[index]);
}
