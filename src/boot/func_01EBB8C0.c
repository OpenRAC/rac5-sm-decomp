typedef struct fio_dev_s fio_dev_t;
struct fio_dev_s {
    int (*recognizes_path)(const char *);
    unsigned char operations[0xc8];
    fio_dev_t *next;
};

extern fio_dev_t *ps2fio_drv_list;

fio_dev_t *func_01EBB8C0(const char *path)
{
    fio_dev_t *device;

    for (device = ps2fio_drv_list; device != 0; device = device->next) {
        if (device->recognizes_path(path))
            return device;
    }
    return 0;
}
