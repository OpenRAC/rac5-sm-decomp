/*
 * USA boot SCUS_976.15 func_01EBFAB8 at 0x01EBFAB8.
 * Pinned prodg2953 compiler and GNU assembler. The isolated SN link
 * reproduces all 68 body bytes.
 * Count forward slashes up to the first NUL. The two callers reject a count
 * of three or greater.
 */

int func_01EBFAB8(const signed char *path)
{
    int count = 0;

    while (*path != 0) {
        if (*path == '/')
            ++count;
        ++path;
    }
    return count;
}
