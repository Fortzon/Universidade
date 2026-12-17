function countFallSteps(pos, vy, gravity) {
    let steps=0;
    while(pos.y>0)
    {
        pos.y += vy;
        vy -= gravity;
       steps++;
    }
    return steps;
}