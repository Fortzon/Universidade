package P2.FiguraGeometrica;

public class Quadrado extends FiguraGeometrica {
    private double lado;

    public Quadrado(double lado)
    {
        if(lado <=0)
        {
            throw new IllegalArgumentException("O lado deve ser positivo");
        }
        this.lado = lado;
    }

    public double getLado()
    {
        return this.lado;
    }

    public double area()
    {
        return lado*lado;
    }
    public double perimetro()
    {
        return 4*lado;
    }

    public boolean equals(Object obj)
    {
        if(this == obj)
        {
            return true;
        }
        if(this.getClass() != obj.getClass() || obj == null)
        {
            return false;
        }
        Quadrado other = (Quadrado) obj;
        return Double.compare(other.lado, lado) == 0;
    }

    public String toString()
    {
        return "Quadrado: [Lado: " +lado + ", Area:" + area() + ", Perimetro:" + perimetro() + "]";
    }
}
