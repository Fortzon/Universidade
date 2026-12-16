package P2.FiguraGeometrica;
public abstract class FiguraGeometrica implements Comparable<FiguraGeometrica>
{
    public abstract double perimetro();
    public abstract double area();

    public int compareTo(FiguraGeometrica outra)
    {
        if(this.getClass().equals(outra.getClass()))
        {
            return Double.compare(this.perimetro(), outra.perimetro());
        }
        return Double.compare(this.area(), outra.area());
    }

    public String toString() {
        return getClass().getSimpleName() + " [perimetro="+ perimetro() + ", area=" + area() + "]";
    }
}