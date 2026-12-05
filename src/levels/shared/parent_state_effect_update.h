    State *state = object->state;
    float duration = 20.0f;

    func_1E7190(&state->render, object, &D_00244AA0);
    func_032890(state, object, state->matrix, &state->angular_velocity, D_00244A38);
    func_1F0B48(&state->effect, state->matrix, object, state->time / duration, object->size);
    func_1E5E58(state, object);
    func_032A98(object, state->index, state->time / duration, D_002273AC);
