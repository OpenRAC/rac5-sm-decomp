/*
 * USA boot SCUS_976.15 func_01EBEC68 at 0x01EBEC68.
 * Pinned prodg2953 compiler and GNU assembler. The isolated SN link
 * reproduces all 64 body bytes.
 * Convert every forward slash to a backslash in place up to the first NUL.
 * Callers pass writable copies of their paths.
 */

void func_01EBEC68(signed char *path)
{
    while (*path != 0) {
        if (*path == '/')
            *path = '\\';
        ++path;
    }
}
