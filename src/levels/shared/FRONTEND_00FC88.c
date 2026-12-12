/* FRONTEND:0x00FC88, 732 bytes. Checks and relocates a loaded REL module header and returns its load status. */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 relocated;
    u8 recognized;
    u8 signature_ok;
    u8 absent;
} LoadStatus;

typedef struct {
    u32 magic;
    u32 flags;
    u32 payload_size;
    u32 checksum;
    u32 data[1];
} RelModule;

extern u8 D_0002FE01;
extern u32 D_0002FE1C;
extern void *rel_memset(void *destination, int value, unsigned int size)
    __asm__("memset");
extern u32 func_0001C530(const void *data, u32 size);

LoadStatus func_00FC88(RelModule *module)
{
    LoadStatus status;
    u32 *flags;
    u32 count;
    u32 count2;
    u32 index;
    u32 checksum;

    rel_memset(&status, 0, sizeof(status));
    status.absent = 1;
    if (module == 0) {
        LoadStatus result = status;
        return result;
    }

    status.absent = 0;
    flags = &module->flags;
    {
        u32 bit = *flags & 1;
        D_0002FE01 = bit;
    }
    if ((*flags & 0x08060100u) == 0) {
        LoadStatus result = status;
        return result;
    }

    status.recognized = 1;
    checksum = module->checksum;
    if (checksum == func_0001C530(module->data, module->payload_size) &&
        checksum == 0xDF858D32u)
        status.signature_ok = 1;

    if (*flags & 2) {
        status.relocated = 1;
        {
            LoadStatus result = status;
            return result;
        }
    }

    *flags |= 2;
    status.relocated = 1;
    flags = (u32 *)((u8 *)flags + 12);
    if (D_0002FE01)
        flags++;
    count = *flags++;
    for (index = 0; index < count; index++, flags++)
        *flags += (u32)module;

    if (D_0002FE01)
        flags++;
    count2 = *flags++;
    for (index = 0; index < count2; index++)
        flags[index] += (u32)module;

    D_0002FE1C = (u32)module;
    {
        LoadStatus result = status;
        return result;
    }
}
