/* RAC5 role
 * Symbol: func_09F4F0
 * Name: InitDrawSystem
 * Kind: descriptive
 * Subsystem: Graphics / Start-up
 * Confidence: high
 * Behavior: Starts the drawing system of a level: it sets up the matrix
 *   stacks with 8 to 32 entries each, the display list, and the texture
 *   manager. The size argument is not read.
 * Evidence: The two named calls set the matrix stack of the Gum library and
 *   initialize a display list database, and func_0A1140 clears the tables of
 *   the texture manager. LEVEL_01:0x0198C8, the start of a level, passes
 *   0x20000.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x09F4F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x09F4F0 */
extern void func_10B9A0(void);
extern char gMatrixStack[];
extern char db_dlist[];
extern void SetMatrixStack__Q34scee3Psp3GumP14ScePspFMatrix4UiUiUiUiUiUi(
    void *, unsigned int, unsigned int, unsigned int,
    unsigned int, unsigned int, unsigned int);
extern void dlib_displist_db_init__FP16DLIB_DISPLIST_DBi(void *, int);
extern void func_0A3E50(void);
extern void func_0A1140(void);

void func_09F4F0(int size)
{
    func_10B9A0();
    SetMatrixStack__Q34scee3Psp3GumP14ScePspFMatrix4UiUiUiUiUiUi(
        gMatrixStack, 8, 8, 0x20, 8, 8, 8);
    dlib_displist_db_init__FP16DLIB_DISPLIST_DBi(db_dlist, 0);
    func_0A3E50();
    func_0A1140();
}
