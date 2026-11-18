import java.util.Scanner;

class MainTest {
    
    public static void main( String[] args ) {
        Pet listAnimals[]={};
        int insertNumber, nDogs=0, nCats=0;
        String type, name, favoriteObject;
        Scanner scanner = new Scanner(System.in);

        System.out.println("Insira o número de animais desejados");
        insertNumber = scanner.nextInt();
        
        for(int i = 0; i< insertNumber;i++)
        {
            System.out.println("Qual o tipo de animal?");
            type = scanner.next();
            type = type.toLowerCase();

            System.out.println("Qual o nome do animal?");
            name = scanner.next();
            if(type.equals("dog"))
            {
                System.out.println("Qual o brinquedo favorito do cão?");
                favoriteObject = scanner.next();
                listAnimals[i] = new Dog(name,favoriteObject);
                nDogs++;
            }
            else{
                listAnimals[i] = new Cat(name);
                nCats++;
            }
        }



    }
}