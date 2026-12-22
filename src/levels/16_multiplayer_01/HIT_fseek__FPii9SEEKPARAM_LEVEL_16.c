/* RAC5 role
 * Symbol: HIT_fseek__FPii9SEEKPARAM
 * Name: HIT_fseek
 * Kind: recovered
 * Subsystem: File system / High level I/O
 * Confidence: high
 * Behavior: Moves the position of an open file. Copies the table of three
 *   seek constants to the stack, selects one with the last argument and passes
 *   the file number minus one, the offset and the constant to func_027160.
 *   Returns the value of that call.
 * Evidence: The boot program contains the same routine under the symbol
 *   HIT_fseek__FPii9SEEKPARAM. func_027160 is the routine named
 *   higIoLseek__Fiii and returns the new file position. The loader of the
 *   player archive passes 0 and the third constant to reach the end of the
 *   file.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0FA698; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0FA698 */
typedef struct {
    float x;
    float y;
    float z;
} V3;

typedef union {
    V3 v;
    int w[4];
} Mix;

extern char D_001D0000[];

extern int func_027160(int, int, int);

int HIT_fseek__FPii9SEEKPARAM(int a, int b, int index)
{
    Mix m;

    m.v = *(V3 *)((char *)D_001D0000 - 0x33A8);
    return func_027160(a - 1, b, m.w[index]);
}
