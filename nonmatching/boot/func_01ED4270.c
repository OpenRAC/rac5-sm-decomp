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
