    struct MotionObject *object = (struct MotionObject *)raw_object;
    struct MotionConfig *config = object->config;
    struct MotionState *state = object->state;

    if (enable == 0) {
        struct MotionHandles *handles = &state->handles;
        struct Obj176790 *spawned;

        func_1E50F0((struct Obj *)object);
        if (handles->attached != 0) {
            func_07FAE8(handles->attached, 1);
            handles->attached = 0;
        }
        if (handles->sound != 0) {
            func_083F98(handles->sound);
            handles->sound = 0;
        }
        func_1E7138((struct S1E7138 *)state->effect);

        spawned = state->spawned;
        if (spawned != 0) {
            func_07FAE8((struct O07C670 *)spawned, 1);
            if (spawned->w_64 & 6) {
                func_07FC48((char *)spawned);
            }
            state->spawned = 0;
        }
    } else {
        state->spawned = func_17B010((struct Obj176790 *)object, config->kind);
        if (state->spawned == 0) {
            func_07FAE8((struct O07C670 *)object, 1);
        }
    }
