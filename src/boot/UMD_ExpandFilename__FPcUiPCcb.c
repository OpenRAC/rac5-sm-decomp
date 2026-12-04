/* UMD_ExpandFilename__FPcUiPCcb -- 0x01E65690, observed body 668 bytes
 * (0x29C; the jr ra delay slot ends at 0x01E65928, followed by one zero
 * alignment word before the static initializer at 0x01E65930).
 *
 * Copies the source path into a 0x100-byte buffer, skips a leading "host"
 * or "cdrom" device prefix while upper-casing ASCII letters and turning
 * backslashes into slashes, collapses repeated slashes, then writes the
 * device path into dst: "cdrom0:" paths verbatim; "host0:" paths verbatim
 * (returning 1) unless they lie under the original project directory,
 * which is re-rooted under the lower-case host prefix; any other path is
 * prefixed with that host directory. Unless flag is set, the remainder is
 * passed to the empty helper at 0x01E65680. dst[size - 1] is always
 * cleared. String operands are the retail .rodata strings at
 * 0x01F1C2B0..0x01F1C318.
 *
 * Measured 28 November 2026: pinned route (cc1 -O2 -G0), compiled .text
 * 668 bytes, FULL_EXACT True against the retail 668-byte body (all
 * relocations resolved against retail symbol addresses). gnu-ee-trial:
 * 672 bytes, first difference at byte 208. Per-branch `*end = 0` stores
 * are required: a single common store lowers the priority of `end` in
 * global allocation and lets cross-jumping merge the two strncpy tails.
 */
extern char *strncpy(char *dst, const char *src, unsigned int n);
extern int strncmp(const char *a, const char *b, unsigned int n);
extern int snprintf(char *dst, unsigned int n, const char *fmt, ...);
extern void func_1E65680(char *path);
extern const char D_01F1C2D0[]; /* host0: device plus the developer project directory, upper case */
extern const char D_01F1C2F8[]; /* the same prefix with a lower-case drive and studio directory */
extern const char D_01F1C318[]; /* the developer project directory without a device */
extern const char D_01F1C2C0[]; /* "cdrom0:" */
extern const char D_01F1C2C8[]; /* "host0:" */
extern const char D_01F1C2F0[]; /* "%s%s" */
extern const char D_01F1C2B8[]; /* "cdrom" */
extern const char D_01F1C2B0[]; /* "host" */

int UMD_ExpandFilename__FPcUiPCcb(char *dst, unsigned int size, const char *src, int flag) {
    char buf[0x100];
    char *p;
    char *s;
    char *d;
    int ret;
    unsigned int n;
    char *end;

    n = size - 1;
    strncpy(buf, src, 0xFF);
    buf[0xFF] = 0;
    if (strncmp(D_01F1C2B0, buf, 4) == 0) {
        p = buf + 4;
    } else if (strncmp(D_01F1C2B8, buf, 5) == 0) {
        p = buf + 5;
    } else {
        p = buf;
    }
    end = dst + n;
    for (; *p != 0; p++) {
        if (*p >= 'a' && *p <= 'z') {
            *p -= 0x20;
        }
        if (*p == '\\') {
            *p = '/';
        }
    }
    s = buf;
    d = buf;
    while (*s != 0) {
        *d++ = *s;
        if (*s++ == '/' && *s == '/') {
            do {
                s++;
            } while (*s == '/');
        }
    }
    *d = *s;
    ret = 0;
    if (strncmp(D_01F1C2C0, buf, 6) == 0) {
        strncpy(dst, buf, n);
        *end = 0;
    } else if (strncmp(D_01F1C2C8, buf, 6) == 0) {
        ret = 1;
        if (strncmp(D_01F1C2D0, buf, 0x1F) == 0) {
            ret = 0;
            snprintf(dst, n, D_01F1C2F0, D_01F1C2F8, buf + 0x1F);
            if (!flag) {
                func_1E65680(buf + 0x1F);
            }
            *end = 0;
        } else {
            strncpy(dst, buf, n);
            *end = 0;
        }
    } else if (strncmp(D_01F1C318, buf, 0x19) == 0) {
        if (!flag) {
            func_1E65680(buf + 0x19);
        }
        snprintf(dst, n, D_01F1C2F0, D_01F1C2F8, buf + 0x19);
        *end = 0;
    } else {
        if (!flag) {
            func_1E65680(buf);
        }
        snprintf(dst, n, D_01F1C2F0, D_01F1C2F8, buf);
        *end = 0;
    }
    return ret;
}
