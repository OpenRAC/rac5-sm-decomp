/* USA boot. The SDK991111 route links all 140 bytes exactly.
   The module-loader check at 0x01ED7F98 already uses the same
   comparison with its own reply buffer and alternate signature.
   Revisit both placements together to share the implementation. */
/* Compare the requested device prefix with the two accepted prefixes. */
extern const char D_01FE7068[];
extern const char D_01EFEF3C[];
extern const char *D_01EFEFF0;
extern int memcmp(const void *a, const void *b, unsigned int size);

int H_check(void) {
    const char *reserved = D_01EFEF3C;
    const char *requested = D_01FE7068;
    int result = 0;
    if (memcmp(requested, reserved, 4) != 0) {
        if (memcmp(requested, D_01EFEFF0, 4) != 0) {
            result = memcmp(reserved, D_01EFEFF0, 4) != 0;
        }
    }
    return result;
}
