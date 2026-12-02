/* USA FRONTEND.REL [0x000478, 0x0004D0).
 * Pinned GCC links 84 of 88 bytes.
 * The first differing word starts at +0x18.
 * Recover the original lifetime of the state byte and the address of the close descriptor field.
 */
typedef struct {
    char pad[16];
    int handle;
} FileRequest;

extern unsigned char D_00027D60, D_00027D61, D_00027D74;
extern FileRequest D_0010A7C0;
extern void func_001808(void);
extern int func_002888(int handle);

void func_000478(void)
{
    D_00027D60 = 0;
    if (D_00027D61) {
        func_001808();
        D_00027D61 = 0;
        if (D_00027D74)
            func_002888(D_0010A7C0.handle);
    }
}
