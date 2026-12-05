    ActorState *state = actor->state;

    func_032890(state, actor, state->matrix, &state->rotation_velocity, D_00244A38);
    func_1E5E58(state, actor);
    func_1F0B48(&state->blend, state->matrix, actor,
                D_0024F950.blend_weight / D_0024F950.reference_weight, actor->height);
    func_1E7190(&state->mode_effect, actor, &D_00244AA0);
