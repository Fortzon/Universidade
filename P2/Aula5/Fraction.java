class Fraction{
    private int denominator;
    private int numerator;
    
    private static int count = 2;

    public Fraction()
    {
        denominator = 0;
        numerator = 1;
    }

    public Fraction(int denominator, int numerator)
    {
        if(denominator==0)
        {
            throw new IllegalArgumentException("Denominador não pode ser zero");
        }
        this.denominator = denominator;
        this.numerator = numerator;
        Simplify();
    }

    public Fraction mult(Fraction other)
    {
        int den = this.denominator*other.denominator;
        int num = this.numerator*other.numerator;
        return new Fraction(den,num);
    }

    private void Simplify()
    {
        double calc;
        while (count < numerator) { 
            calc = denominator / count;
            if(calc == (int)calc){
                denominator= denominator/count;
                numerator= numerator/count;
                count=2;
            }
            count++;
        }
    }

    public Fraction add(Fraction other)
    {
        this.denominator = this.denominator*other.numerator;
        this.numerator = this.numerator*other.denominator;
        other.denominator = this.numerator*other.denominator;
        other.numerator = this.numerator;
        this.denominator= this.denominator+other.denominator;
        return new Fraction(this.denominator, other.denominator);
    }

    public String toString()
    {
        String numS, denS;
        denS = String.valueOf(denominator);
        numS = String.valueOf(numerator);
        return denS+"/"+numS;
    }

}