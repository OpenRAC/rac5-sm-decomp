/*
 * USA boot [0x01ED4DE0, 0x01ED4ECC), followed by one zero alignment word.
 * The file RPC call uses the original bounded retry and delay progression.
 * The caller can disable retries with the final flag.
 */

typedef void (*SifRpcCompletion)(void *);

extern int sceSifCallRpc(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         SifRpcCompletion completion, void *argument);
extern int DelayThread(unsigned int microseconds);

int func_01ED4DE0(void *client, int command, int mode, void *request,
                  int request_size, void *reply, int reply_size,
                  SifRpcCompletion completion, void *argument, int no_retry)
{
    int attempt = 0;
    int delay = 1;
    int failed;

    do {
        failed = sceSifCallRpc(client, command, mode, request, request_size,
                               reply, reply_size, completion, argument) < 0;
        if (!failed || no_retry)
            break;
        DelayThread(delay * 1000);
        if (delay < 127)
            delay *= 2;
    } while (++attempt < 101);

    /* The filesystem callers test this 0-or-1 result as a signed integer. */
    return failed;
}
