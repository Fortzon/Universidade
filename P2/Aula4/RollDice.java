/*
    Introduction to OOP with Java (5th Ed), McGraw-Hill

    Wu/Otani

    File: RollDice.java

*/

class RollDice {
    
    //Simulates the rolling of three dice
    public static void main( String[] args ) {
        
        Die dice;
        int roll1, roll2, roll3;
        
        dice   = new Die( );
        
        dice.roll();
        roll1 = dice.getNumber();
        dice.roll();
        roll2 = dice.getNumber();
        dice.roll();
        roll3 = dice.getNumber();
        
        System.out.println("Results are " + roll1 + "  " + roll2 + "  " + roll3);
       
    }
}