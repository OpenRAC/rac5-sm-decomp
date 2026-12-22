/* RAC5 role
 * Symbol: func_134718
 * Name: SetEnginePlumeHeight
 * Kind: descriptive
 * Subsystem: Giant Clank / Engine effect
 * Confidence: medium
 * Behavior: Sets the height of the engine plume. Multiplies the factor by
 *   the first value of the row of D_00171AF0 that the current index selects,
 *   and stores it in the model data of the current engine object. Does nothing
 *   while the index is -1.
 * Evidence: The update function of the engine effect passes the progress of
 *   the effect as the factor. The rows have 12 bytes; their other two values
 *   are not used here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x134718, LEVEL_21.REL + 0x134718; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x134718 */
typedef struct {
    void *p;
    int pad[0x4E];
    int f_13C;
} S;

extern S D_002F4F88;
extern char D_00171AF0[];

void func_134718(float f12)
{
    int n = D_002F4F88.f_13C;

    if (n != -1) {
        int off = n * 0xC;
        char *table = D_00171AF0;
        void *p = D_002F4F88.p;
        void *t = *(void **)((char *)p + 0x48);
        char *e = table + off;
        *(float *)((char *)t + 0x8) = f12 * *(float *)e;
    }
}
