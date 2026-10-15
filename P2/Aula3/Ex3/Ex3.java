
import java.util.Scanner;


public class Ex3{


    private static double CelciusToFahrenheit(float C)
    {
        double F = 1.8*C+32;
        return F;
    }


    private static double FahrenheitToCelcius(float F)
    {
        double C = (5/9f)*(F-32);
        return C;
    }

    public static void main(String[] args)
    {

        Scanner scanner = new Scanner(System.in);
        float C = scanner.nextFloat();
        System.out.println("Fahrenheit: "+CelciusToFahrenheit(C));
        float F = scanner.nextFloat();
        System.out.println("Celcius: "+FahrenheitToCelcius(F));
        scanner.close();
    }
}