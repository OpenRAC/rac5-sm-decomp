/* USA SCUS_976.15, 0x01EBAF00, 92-byte body.
 * Appends a slash when the current path lacks one, then appends the
 * component. The last-byte check assumes a nonempty path.
 */
extern unsigned int strlen(const char *);
extern char *strcat(char *, const char *);

void func_01EBAF00(char *path, const char *component)
{
    if (path[strlen(path) - 1] != '/')
        strcat(path, "/");
    strcat(path, component);
}
