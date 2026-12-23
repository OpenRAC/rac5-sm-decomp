/* RAC5 role
 * Symbol: func_01ED2258
 * Name: PutDebugCharacter
 * Kind: descriptive
 * Subsystem: Kernel library / Debug output
 * Confidence: high
 * Behavior: Collects characters in a 128-byte line and sends the line with
 *   kputs at a newline or when 126 characters are stored.
 * Evidence: The body at 0x01ED32C0, the output function of scePrintf, passes
 *   every character here. The count is D_01EFEF4C and the line D_01FE3D40.
 * Scope: SCUS_976.15, BOOT 0x01ED2258, one placement
 */

/* USA boot 0x01ED2258, 176 bytes. */
extern int D_01EFEF4C;          /* characters in the line */
extern char D_01FE3D40[0x80];   /* the line */
extern int kputs(const char *message);

void func_01ED2258(int ch)
{
    if (D_01EFEF4C >= 0x7E) {
        D_01EFEF4C = 0;
        D_01FE3D40[0x7F] = 0;
        kputs(D_01FE3D40);
    }
    if (ch == '\n') {
        D_01FE3D40[D_01EFEF4C] = ch;
        D_01FE3D40[D_01EFEF4C + 1] = 0;
        D_01EFEF4C = 0;
        kputs(D_01FE3D40);
    } else {
        D_01FE3D40[D_01EFEF4C++] = ch;
    }
}
