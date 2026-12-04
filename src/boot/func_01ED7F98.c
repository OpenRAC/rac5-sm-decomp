/*
 * USA boot [0x01ED7F98, 0x01ED8024), reconstructed from retail.
 * Isolated SN link with sdk991111 -O2 -G0 and pinned GNU as matches all
 * 140 body bytes. The following zero alignment word is outside the body.
 * The module-loader version check and the file-service check have separate
 * reply buffers and alternate signature pointers. Review the shared
 * inline binding and run the complete boot gate before promotion.
 */
extern int memcmp(const void *left, const void *right, unsigned int count);
extern unsigned char D_01FE7528[4];
extern const unsigned char D_01EFEF3C[4];
extern const unsigned char *D_01EFEFFC;

int func_01ED7F98(void)
{
    const unsigned char *built_in = D_01EFEF3C;
    const unsigned char *reported = D_01FE7528;
    int result = 0;

    /* A match between any pair of signatures clears the version check. */
    if (memcmp(reported, built_in, 4) != 0 &&
        memcmp(reported, D_01EFEFFC, 4) != 0) {
        result = memcmp(built_in, D_01EFEFFC, 4) != 0;
    }
    return result;
}
