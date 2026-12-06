typedef struct eh_context {
    void *handler_label;
    void **dynamic_handler_chain;
    void *info;
    void *table_index;
} eh_context;
