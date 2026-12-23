/* RAC5 role
 * Symbol: func_01ED8590
 * Name: LoadModuleByPath
 * Kind: descriptive
 * Subsystem: SIF / Module loading
 * Confidence: high
 * Behavior: Asks the module service to load a module from a path with up to
 *   252 bytes of arguments. Stores the second reply word and returns the
 *   first, or a negative error when the service cannot be reached, has the
 *   wrong version or fails.
 * Evidence: sceSifLoadModule calls this body with command 0. The request
 *   block D_01FE7300 and the client D_01FE7500 are those of sceSifStopModule.
 * Scope: SCUS_976.15, BOOT 0x01ED8590, one placement
 */

/* USA boot 0x01ED8590, 548 bytes. */
typedef struct {
    char bytes[0xFC];
} ModuleArguments;

typedef struct {
    int argument_bytes_or_result;
    int reply;                      /* 0x04 */
    char path[0xFC];                /* 0x08 */
    ModuleArguments arguments;      /* 0x104 */
} ModuleRequest;

extern ModuleRequest D_01FE7300;
extern unsigned char D_01FE7500[];
extern int func_01ED7E98(void);
extern int func_01ED7F98(void);
extern int sceSifCallRpc(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument);
extern void *memcpy(void *destination, const void *source, unsigned int size);
extern char *strncpy(char *destination, const char *source, unsigned int size);

int func_01ED8590(const char *path, int length, const char *arguments, int *reply, int command)
{
    int result;

    if (func_01ED7E98() < 0)
        return -0x10000;
    if (func_01ED7F98() != 0)
        return -0x10004;
    strncpy(D_01FE7300.path, path, 0xFC);
    D_01FE7300.path[0xFB] = 0;
    if (arguments != 0) {
        if (length > 0xFC) {
            D_01FE7300.arguments = *(const ModuleArguments *)arguments;
            D_01FE7300.argument_bytes_or_result = 0xFC;
        } else {
            memcpy(D_01FE7300.arguments.bytes, arguments, length);
            D_01FE7300.argument_bytes_or_result = length;
        }
    } else {
        D_01FE7300.arguments.bytes[0] = 0;
        D_01FE7300.argument_bytes_or_result = 0;
    }
    if (sceSifCallRpc(D_01FE7500, command, 0, &D_01FE7300, 0x200, &D_01FE7300, 8, 0, 0) < 0)
        return -0x10001;
    result = D_01FE7300.argument_bytes_or_result;
    *reply = D_01FE7300.reply;
    return result;
}
