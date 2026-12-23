/* RAC5 role
 * Symbol: func_01EC03B0
 * Name: OpenCardDirectory
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Opens a memory card directory: makes the path absolute, checks
 *   that it exists, reserves a directory handle and stores port, slot and the
 *   search path with an asterisk. Returns the handle or a negative error, -2
 *   for a path that is missing, too long or too deep.
 * Evidence: mcdrvRegisterDevices stores this address in the directory open
 *   slot of the memory card driver. The body calls func_01EBFDB8,
 *   func_01EBFAB8, func_01EBFB00, func_01EC0960 and func_01EBFD00 and fills
 *   D_01FDB850.
 * Scope: SCUS_976.15, BOOT 0x01EC03B0, one placement
 */

/* USA boot 0x01EC03B0, 324 bytes. */
typedef struct {
    int port;
    int slot;
    int entries_read;
    int continued;
    char path[0x44];
    int used;
} CardDirectory;

typedef struct {
    unsigned char status[64];
} FileStatus;

extern CardDirectory D_01FDB850[8];
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern int strcmp(const char *, const char *);
extern unsigned int strlen(const char *);
extern int func_01EBFAB8(const signed char *path);
extern const char *func_01EBFB00(const char *path);
extern int func_01EBFD00(void);
extern int func_01EBFDB8(const char *path, char *card_path);
extern int func_01EC0960(const char *path, void *stat);
extern const char D_01F261B8[];   /* "/" */
extern const char D_01F26228[];   /* "*" */
extern const char D_01F26230[];   /* "/" and "*" */

int func_01EC03B0(const char *path)
{
    FileStatus status;
    char card_path[72];
    int result;
    int fd;

    if (func_01EBFDB8(path, card_path) == 0)
        return -2;
    if (func_01EBFAB8((const signed char *)card_path) >= 3)
        return -2;
    if (strlen(func_01EBFB00(card_path)) != 0) {
        result = func_01EC0960(path, &status);
        if (result < 0)
            return result;
    }
    fd = func_01EBFD00();
    if (fd < 0)
        return fd;
    D_01FDB850[fd].port = path[2] - '0';
    D_01FDB850[fd].slot = path[3] - '0';
    strcpy(D_01FDB850[fd].path, card_path);
    if (strcmp(card_path, D_01F261B8) == 0)
        strcat(D_01FDB850[fd].path, D_01F26228);
    else
        strcat(D_01FDB850[fd].path, D_01F26230);
    D_01FDB850[fd].entries_read = 0;
    D_01FDB850[fd].continued = 0;
    return fd;
}
