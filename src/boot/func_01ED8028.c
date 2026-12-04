/*
 * USA boot [0x01ED8028, 0x01ED8230), reconstructed from retail.
 * Isolated SN link with sdk991111 -O2 -G0 and pinned GNU as matches all
 * 520 body bytes. The accepted sceSifLoadModuleBuffer wrapper reaches this
 * entry through its func_1ED8028 linker alias.
 * The shared request layout and bounded argument copy follow sceSifStopModule.
 * Review that alias and the existing module request declarations before
 * running the complete boot gate.
 */
typedef struct {
    char bytes[0xFC];
} ModuleArguments;

typedef struct {
    int module_or_result;
    int argument_bytes_or_reply;
    char path_or_reserved[0xFC];
    ModuleArguments arguments;
} ModuleRequest;

extern ModuleRequest D_01FE7300;
extern unsigned char D_01FE7500[];
extern int func_01ED7E98(void);
extern int func_01ED7F98(void);
extern int sceSifCallRpc(void *client, int command, int mode, void *request,
                        int request_size, void *reply, int reply_size,
                        void (*completion)(void *), void *argument);
extern void *memcpy(void *destination, const void *source, unsigned int count);

int func_01ED8028(void *module, int length, const char *arguments, int *reply_word)
{
    if (func_01ED7E98() < 0) {
        return -0x10000;
    }
    if (func_01ED7F98() != 0) {
        return -0x10004;
    }

    /* The first request word carries the 32-bit module buffer address. */
    D_01FE7300.module_or_result = (int)module;
    if (arguments != 0) {
        if (length > 0xFC) {
            D_01FE7300.arguments = *(const ModuleArguments *)arguments;
            D_01FE7300.argument_bytes_or_reply = 0xFC;
        } else {
            memcpy(D_01FE7300.arguments.bytes, arguments, length);
            D_01FE7300.argument_bytes_or_reply = length;
        }
    } else {
        D_01FE7300.argument_bytes_or_reply = 0;
    }

    if (sceSifCallRpc(D_01FE7500, 6, 0, &D_01FE7300, 0x200,
                      &D_01FE7300, 8, 0, 0) < 0) {
        return -0x10001;
    }

    {
        int module_status = D_01FE7300.module_or_result;
        *reply_word = D_01FE7300.argument_bytes_or_reply;
        return module_status;
    }
}
