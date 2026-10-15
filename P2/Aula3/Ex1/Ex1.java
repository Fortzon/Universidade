

public class Ex1{

    private static void Ex1_a(int i, int j, float x)
    {
        System.out.println(i/j);
        System.out.println("Ex a: "+(x+1.5)/(250.1*(i/j)));
    }

    private static void Ex1_b(int i, int j, float x)
    {
        System.out.println("Ex b: "+x+1.5 / 250.0 * i/j);
    }

    private static void Ex1_c(int i,int j, int k, float x, float y)
    {
        System.out.println("Ex c: " + -x*-y*(i+j)/k);
    }

    private static void Ex1_d(int i, float y)
    {
        System.out.println("Ex d: " + (i/5)*y);
    }

    private static void Ex1_e(int i,int j,int k)
    {
        System.out.println(Math.min(i,Math.min(j,k)));
    }

    private static void Ex1_f()
    {
       // System.out.println(Math.exp(3, 2));

       // Não é válida porque Math.exp somente leva um argumento, para corrigir devemos usar o Math.pow(3,2).
    }

    public static void Ex1_g(float x, float y)
    {
        System.out.println(y%x);
    }

    public static void Ex1_h()
    {
        System.out.println(Math.pow(3,2));
    }

    public static void Ex1_i(int k, float y)
    {
        System.out.println((int) y%k);
    }

    public static void Ex1_j(int i, float y)
    {
        System.out.println(i/5*y);
    }

    public static void main(String[] args)
    {
        int i=3, j=4, k=5;
        float x=34.5f, y=1225f;
        Ex1_a(i,j,x);
        Ex1_b(i,j,x);
        Ex1_c(i,j,k,x,y);
        Ex1_d(i,y);
        Ex1_e(i,j,k);
        Ex1_g(x,y);
        Ex1_h();
        Ex1_i(k,y);
        Ex1_j(i,y);


    }
}