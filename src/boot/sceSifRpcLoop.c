/* RAC5 role
 * Symbol: sceSifRpcLoop
 * Name: sceSifRpcLoop
 * Kind: recovered
 * Subsystem: System / Remote calls
 * Confidence: high
 * Behavior: Serves one remote-call queue for ever. It runs every pending
 *   request in order and puts the calling thread to sleep when the queue is
 *   empty.
 * Evidence: The boot symbol table names this address. sceSifGetNextRequest
 *   takes the requests, sceSifExecRequest runs each one, and SleepThread waits
 *   for the next wake-up.
 * Scope: SCUS_976.15, BOOT 0x01ED4CA0, one placement
 */

/* USA boot 0x01ED4CA0, 64 bytes. */
typedef struct SifServer SifServer;
typedef struct SifQueue SifQueue;

extern SifServer *sceSifGetNextRequest(SifQueue *queue);
extern void sceSifExecRequest(SifServer *server);
extern int SleepThread(void);

void sceSifRpcLoop(SifQueue *queue)
{
    SifServer *server;

    for (;;) {
        while ((server = sceSifGetNextRequest(queue)) != 0)
            sceSifExecRequest(server);
        SleepThread();
    }
}
