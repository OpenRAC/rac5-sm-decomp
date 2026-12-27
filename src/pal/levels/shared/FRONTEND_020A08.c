/* RAC5 role
 * Symbol: func_020A08
 * Name: GetAutosaveErrorText
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return 0x1AA6 for autosave failure, 0x1AA7 for card removal or zero for an
 *   unknown status.
 * Evidence: func_020A38 maps status 0x20000 or 0x10000 through this lookup. Both texts
 *   warn that autosave is disabled.
 * Scope: SCES_550.19, FRONTEND.REL + 0x021B38
 */
int func_020A08(int param_1)
{
    switch (param_1) {
    case 0x20000:
        return 0x1AA6;
    case 0x10000:
        return 0x1AA7;
    }
    return 0;
}
