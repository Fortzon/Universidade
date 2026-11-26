class SquareRoot{
    private double num;

    public SquareRoot(double n) 
    {
        if(n<0)
        {
            throw new IllegalArgumentException(n+" < 0");
        }
        else{
            num = n;
        }
    }

    private double computeNewton(double n, double epsilon)
    {
        double t = n;
        while (Math.abs(t - n/t) > epsilon*t)
        {
            t = (n/t+t) / 2.0;
        }
        return t;
    }

    public double compute(double epsilon) throws IllegalArgumentException
    {
        if(epsilon<=0)
        {
            throw new IllegalArgumentException(epsilon+" <= 0");
        }
        return computeNewton(num, epsilon);
            
    }
    

}