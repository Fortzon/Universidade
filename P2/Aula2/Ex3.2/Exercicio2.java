/* 
Exercicio 2 de java
*/

import java.util.Scanner;

class Exercicio2{
    public static void main(String args[]){
        Scanner scanner;
        scanner = new Scanner (System.in);
        System.out.println("Enter your first name");
        String firstName = scanner.next();
        System.out.println("Enter your middle name");
        String middleName = scanner.next();
        System.out.println("Enter your last name");
        String lastName = scanner.next();
        System.out.println(firstName + " " + String.valueOf(middleName.charAt(0)) + ". " + lastName);
    }
}