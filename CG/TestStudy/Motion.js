function hero_step(model)
{
    switch(model.motion)
    {
        case 0:

            break;
        case 1:
            model.hero.x = model.hero.x + model.step_size;
            break;

        case 2:
            model.hero.x = model.hero.x - model.step_size;
            break;
        case 3:
            model.hero.y = model.hero.y - model.step_size;
            break;
        case 4:
            model.hero.y = model.hero.y + model.step_size;
            break;
    }
    return model.hero;
}