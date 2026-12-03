/* USA FRONTEND.REL:0x0140E0, 44-byte dialog wrapper.
 * Pinned C reproduced all 21 isolated links with per-module call targets.
 * The shared strict link still needs independent accepted controls for the
 * local dialog callees. The following 12-byte interval is outside this body.
 */
/* USA FRONTEND.REL:0x0140E0, 44-byte dialog wrapper.
 * Pinned compiler and gnu-ee-trial assembler reproduce the representative.
 * All 21 isolated links reproduce after binding the per-module callee.
 * The shared resolver binding and accepted callers' text pointer types need
 * review. A following 12-byte interval includes an unowned nonzero word.
 */
extern void func_014180(int mode, int x, int y, const char *text,
                        const char *first_option, const char *second_option);

void func_0140E0(int mode, const char *text, const char *first_option,
                 const char *second_option)
{
    func_014180(mode, 239, 135, text, first_option, second_option);
}
