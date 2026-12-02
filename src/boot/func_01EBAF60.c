void func_01EBAF60(char *path)
{
    char *p = path;
    int separators = 0;

    while (*p != '\0') {
        if (*p == '/') {
            path = p;
            ++separators;
        }
        ++p;
    }
    if (separators >= 2)
        path[0] = '\0';
    else
        path[1] = '\0';
}
