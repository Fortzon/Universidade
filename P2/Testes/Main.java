import java.util.Scanner;

public class Main{
    public static void main(String[] args)
    {
        Scanner scanner = new Scanner(System.in);
        Car Car1 = new Car();
        System.out.println("olá mundo");

        System.out.println("Insira o nome do tipo de veiculo");
        Car1.name = scanner.next();
        System.out.println("Insira o ano do veiculo");
        Car1.year = scanner.nextInt();
        System.out.println("Insira a cor do veiculo");
        Car1.color = scanner.next();
        System.out.println("Insira o motor do veiculo");
        Car1.motor = scanner.next();
        System.out.println("Insira o modelo do carro");
        Car1.model = scanner.next();

        System.out.println("O seu veículo é um " + Car1.name + " e é do ano " + Car1.year + " e é da cor " + Car1.color + ", com o motor " + Car1.motor + " e o seu modelo é: " + Car1.model + ".");
    }
}

class Vehycle {
    String name;
    int year;

}

class Car extends Vehycle{
    String color;
    String motor;
    String model;
}