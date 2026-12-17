function centroid3D(vertices) {
    let Cx=0,Cy=0,Cz=0;
    for(let i = 0; i<vertices.length;i++)
    {
        Cx += vertices[i].x;
        Cy += vertices[i].y;
        Cz += vertices[i].z;
    }
    Cx = Cx / vertices.length;
    Cy = Cy / vertices.length;
    Cz = Cz / vertices.length;

    return{ x: Cx, y: Cy, z: Cz};
}