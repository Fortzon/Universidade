package P2.FiguraGeometrica;

public class Retangulo extends FiguraGeometrica{
    private double comprimento;
    private double largura;

    public Retangulo(double comprimento, double largura)
    {
        if(comprimento<=0 || largura <= 0)
        {
            throw new IllegalArgumentException("Os lados devem ter tamanhos positivos");
        }
        this.comprimento = comprimento;
        this.largura = largura;
    } 

    public double getLength()
    {
        return this.comprimento;
    }

    public double getHeigth()
    {
        return this.largura;
    }

    public double perimetro()
    {
        return 2*comprimento+2*largura;
    }

    public double area()
    {
        return comprimento*largura;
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
        Retangulo other = (Retangulo) obj;
        return Double.compare(other.largura, largura)==0 && Double.compare(other.comprimento, comprimento)==0;
    }

    public String toString()
    {
        return "Retângulo: [Comprimento: " + this.comprimento + ", Largura: " + this.largura + ", Area: " + area() + ", Perimetro: " + perimetro() + "]";
    }

}
