/* RAC5 role
 * Symbol: func_01ED4270
 * Name: FindRpcServer
 * Kind: descriptive
 * Subsystem: SIF / Remote calls
 * Confidence: high
 * Behavior: Searches the server lists of all receive queues for a service id.
 *   Returns the matching server record or null.
 * Evidence: func_01ED4048 calls this body with the shared remote-call state.
 *   Each queue links its servers at offset 0x38 and the next queue at offset
 *   0x14.
 * Scope: SCUS_976.15, BOOT 0x01ED4270, one placement
 */

/* USA boot 0x01ED4270, 76 bytes. Only the fields read here are named. */
struct SifServer {
    unsigned int service_id;
    unsigned char reserved[0x34];
    struct SifServer *link;
};

struct SifQueue {
    unsigned char reserved[8];
    struct SifServer *head;
    unsigned char tail[8];
    struct SifQueue *link;
};

struct SifQueueRoot {
    unsigned char reserved[0x28];
    struct SifQueue *head;
};

struct SifServer *func_01ED4270(unsigned int service_id, struct SifQueueRoot *root)
{
    struct SifQueue *queue = root->head;

    while (queue) {
        struct SifServer *server = queue->head;

        while (server) {
            if (server->service_id == service_id)
                return server;
            server = server->link;
        }
        queue = queue->link;
    }
    return 0;
}
