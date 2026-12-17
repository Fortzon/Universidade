function pol2cart(d,a)
{
    return{
        x: d*Math.cos(a),
        y: d*Math.sin(a)
    }
}

function cart2pol(x,y)
{
    return{
        d: Math.sqrt(Math.pow(x,2)+Math.pow(y,2)),
        a: Math.atan2(y,x)
    }
}