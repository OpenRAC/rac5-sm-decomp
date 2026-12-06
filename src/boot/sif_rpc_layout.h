#ifndef RAC5_BOOT_SIF_RPC_LAYOUT_H
#define RAC5_BOOT_SIF_RPC_LAYOUT_H

typedef struct SifServer SifServer;
typedef struct SifQueue SifQueue;
typedef void *(*SifRpcFunction)(int procedure, void *buffer, int size);

struct SifServer {
    unsigned int service_id;
    SifRpcFunction function;
    void *buffer;
    unsigned char unknown_0c[4];
    unsigned int auxiliary_word_10;
    unsigned int auxiliary_word_14;
    unsigned char unknown_18[0x20];
    SifServer *link;
    SifServer *next_request;
    SifQueue *queue;
};

struct SifQueue {
    int worker_thread_id;
    int request_active;
    SifServer *head;
    SifServer *pending_head;
    SifServer *pending_tail;
    SifQueue *link;
};

typedef struct {
    int pid;
    void *pkt_table;
    int pkt_table_len;
    int unk0C;
    int unk10;
    void *rdata_table;
    int rdata_table_len;
    void *client_table;
    int client_table_len;
    int rdata_table_idx;
    SifQueue *queue_head;
} SifRpcData;

#endif
