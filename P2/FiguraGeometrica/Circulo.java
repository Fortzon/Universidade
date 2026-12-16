package P2.FiguraGeometrica;

public class Circulo extends FiguraGeometrica {
    private double raio;

    public Circulo(double raio)
    {
        if(raio<=0)
        {
            throw new IllegalArgumentException("O raio deve ser positivo");
        }
        this.raio = raio;    
    }

    public double getRaio()
    {
        return this.raio;
    }

    public double perimetro()
    {
        return 2*Math.PI*raio;
    }

    public double area(){
        return Math.PI*(raio*raio);
    }

    public boolean equals(Object obj)
    {
        if(this == obj){
            return true;
        }
        if(obj == null || getClass() != obj.getClass())
        {
            return false;
        }
        Circulo other = (Circulo) obj;
        return Double.compare(raio, other.raio)==0;
    }

    public String toString()
    {
        return "Circulo: [Raio: " + this.raio + ", Area: " + area() + ", Perimetro: " + perimetro() + "]";
    }
}
