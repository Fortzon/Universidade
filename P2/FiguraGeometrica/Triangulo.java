package P2.FiguraGeometrica;

public class Triangulo extends FiguraGeometrica{
    private double a;
    private double b;
    private double c;

    public Triangulo(double a, double b, double c)
    {
        if(a<=0||b<=0||c<=0||a+b<=c||a+c<=b||b+c<=a)
        {
            throw new IllegalArgumentException("Os valores dos lados devem ser positivos");
        }
        this.a=a;
        this.b=b;
        this.c=c;
    }

    public double perimetro()
    {
        return a+b+c;
    }

    public double area()
    {
        double s = perimetro() / 2;
        return Math.sqrt(s * (s-a)*(s-b)*(s-c));
    }

    public boolean equals(Object obj)
    {
        if(obj == this)
        {
            return true;
        }
        if(obj == null || obj.getClass() != this.getClass())
        {
            return false;
        }
        Triangulo other = (Triangulo) obj;
        return Double.compare(other.a, this.a)==0 && Double.compare(other.b,this.b)==0 && Double.compare(other.c, this.c)==0;
    }

    public String toString()
    {
        return "Triângulo: [Lado1: " + a + ", Lado2: " + b + ", Lado3: " + c + ", Area: " + area() + ", Perimetro: " + perimetro() + "]";
    }
}
