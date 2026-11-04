class Temperature {
    private double temp;
    private boolean convert;

    private double toFahrenheit(){
        
        double F = 1.8*temp+32;
        return F;
    }

    private double toCelsius(){
        return temp;
    }

    public double convertTemp(){
        if(convert==false)
        {
            temp = toCelsius();
        }
        else if(convert==true)
        {
            temp = toFahrenheit();
        }
        
        return temp;
    }

    public Temperature(double Temp, boolean Convert)
    {
        temp = Temp;
        convert = Convert;
    }

}