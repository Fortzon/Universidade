function lerp(p1, p2, t) {
    const lerp = {x:0,y:0,z:0};
    lerp.x = p1.x + (p2.x-p1.x)*t;
    lerp.y = p1.y + (p2.y-p1.y)*t;
    lerp.z = p1.z + (p2.z-p1.z)*t;
    return lerp;
}