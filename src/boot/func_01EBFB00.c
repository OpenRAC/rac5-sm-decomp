/* USA SCUS_976.15, 0x01EBFB00, 96-byte body.
 * Finds the path component after the last slash. The backward scan assumes
 * that a slash is present.
 */
const char *func_01EBFB00(const char *path)
{
    while (*path != '\0')
        ++path;

    while (*path != '/')
        --path;

    return path + 1;
}
