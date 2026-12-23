/* RAC5 role
 * Symbol: func_01EBFDB8
 * Name: NormalizeCardPath
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Turns the path behind the device name into an absolute memory
 *   card path without single and double dots. Copies it to the target and
 *   returns 1, or returns 0 when it has more than 64 characters.
 * Evidence: The open, rename, removal, status and directory operations of
 *   the memory card driver call it before the card library. The body skips the
 *   five characters of the device name and works with strcmp, strncmp and
 *   strcpy.
 * Scope: SCUS_976.15, BOOT 0x01EBFDB8, one placement
 */

/* USA boot 0x01EBFDB8, 536 bytes. */
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern int strcmp(const char *, const char *);
extern int strncmp(const char *a, const char *b, unsigned int n);
extern unsigned int strlen(const char *);

int func_01EBFDB8(const char *path, char *card_path)
{
    char buffer[1024];
    char *p;
    char *rest;

    if (path[5] != '/')
        strcpy(buffer, "/");
    else
        buffer[0] = '\0';
    strcat(buffer, path + 5);
    for (p = buffer; *p != '\0'; ) {
        if (strcmp(p, "/.") == 0 || (strlen(p) >= 3 && strncmp(p, "/./", 3) == 0))
            strcpy(p, p + 2);
        else
            p++;
    }
    for (p = buffer; *p != '\0'; ) {
        if (p == buffer) {
            if (strcmp(buffer, "/..") == 0) {
                buffer[1] = '\0';
                break;
            }
            if (strlen(buffer) >= 4 && strncmp(buffer, "/../", 4) == 0)
                strcpy(buffer, buffer + 3);
            else
                p++;
        } else {
            if (strcmp(p, "/..") == 0) {
                do {
                    p--;
                } while (*p != '/');
                p[1] = '\0';
                break;
            }
            if (strlen(p) >= 4 && strncmp(p, "/../", 4) == 0) {
                rest = p + 3;
                do {
                    p--;
                } while (*p != '/');
                strcpy(p, rest);
            } else {
                p++;
            }
        }
    }
    if (strlen(buffer) >= 65)
        return 0;
    strcpy(card_path, buffer);
    return 1;
}
