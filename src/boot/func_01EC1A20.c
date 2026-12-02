/*
 * USA boot SCUS_976.15, func_01EC1A20. Reconstructed from the retail
 * program.
 * Measured on 2 December 2026 with sdk991111sq, -O2 -G0, pinned GNU as and
 * SN ld.
 * Exact at the isolated link for all 124 body bytes.
 * Removes a terminal ISO version suffix ;1 and then removes a terminal dot.
 * It preserves retail's repeated length calls and lack of a short-name
 * guard.
 * Supply the existing string data address and confirm the directory caller's
 * minimum-length contract at integration.
 * This attempt remains outside accepted boot C.
 */
extern unsigned int boot_strlen(const char *text) __asm__("strlen");
extern int strcmp(const char *left, const char *right);
extern const char D_01F26300[];

void func_01EC1A20(char *name)
{
    unsigned int suffix = boot_strlen(name) - 2;

    if (strcmp(name + suffix, D_01F26300) == 0)
        name[boot_strlen(name) - 2] = '\0';

    if (name[boot_strlen(name) - 1] == '.')
        name[boot_strlen(name) - 1] = '\0';
}
