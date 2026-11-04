class MainTest {
    
    public static void main( String[] args ) {
        Fraction fraction, fraction2;
        int den=122, num=30;
        fraction = new Fraction(den,num);
        den=50; num=2;
        fraction2 = new Fraction(den,num);

        System.out.println(fraction.add(fraction2));
        System.out.println(fraction.mult(fraction2));
        System.out.println(fraction.toString());

    }
}