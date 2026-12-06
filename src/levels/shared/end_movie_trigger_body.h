    int *state;


    if (object->mode != 4) {
        TriggerContext *context = &D_00235140;
        state = object->state;
        if (func_084708(object->config->trigger, context->position) &&
            object->mode != 3) {
            func_0267A8(object->id, 1, (int)func_16C7D0, 0, (int)object, *state, 1);
            object->mode = 3;
        }
    }
