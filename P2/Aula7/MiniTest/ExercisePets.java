import java.util.ArrayList;
import java.util.Scanner;

class MainTest {
    
    public static void main( String[] args ) {
        ArrayList<Pet> petList = new ArrayList<>();
        Scanner scanner = new Scanner(System.in);

        while(scanner.hasNextLine())
        {
            String line = scanner.nextLine();

            if (line.isEmpty()) {
                break;
            }

            if(line.length() >= 3 && (line.charAt(0)=='d' || line.charAt(0)=='c') && line.charAt(1) == ' ')
            {
                char species = line.charAt(0);
                String name = line.substring(2).trim();

                if (name.isEmpty()) {
                    System.out.println("ERR");
                    continue;
                }

                Pet pet;
                if (species == 'd') {
                    pet = new Dog(name);
                } else {
                    pet = new Cat(name);
                }
                
                petList.add(pet);
                System.out.println("OK");
            } 
            else 
            {
                System.out.println("ERR");
            }
            for (Pet p : petList) {
            System.out.println(p.toString());
        }

        scanner.close();
        }
    }
}