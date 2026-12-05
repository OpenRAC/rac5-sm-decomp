    Context *context = object->context;
    if (context->flags & 1) {
        if (context->player == event->player) {
            func_0A7FA8(D_001D3660, (void *)0x69E);
        } else {
            char *name = func_1165C8(event->player);
            char *buffer = D_002E4B58;
            const char *format = func_10F330(0x672);
            sprintf(buffer, format, name != 0 ? name : D_001D3670);
            func_115560(event->player->display_id);
            func_0A8098(buffer, 0, (void *)0x5A);
        }
    }
