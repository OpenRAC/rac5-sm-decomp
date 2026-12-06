/* Return the final component of a device-qualified file path. */
char *func_01EBAE98(char *path)
{
    while (*path != '\0')
        ++path;
    while (*path != '/' && *path != ':')
        --path;
    return path + 1;
}
