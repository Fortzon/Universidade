public class Ex2{

    public static double Ex2_a(int i, int j)
    {
        /*float*/ 
        double w = Math.pow(3,Math.pow(i, j));
        return w;
        /*
        Impossivel pois conversão de tipos causa erro, para funcionar o Math.pow retorna o tipo double. por isso colocamos w como double.
        */
    }

    public static float Ex2_b(int i, float x)
    {
        float v = x/i;
        return v;
    }

    public static double Ex2_c(int k, float y)
    {
        double w = Math.ceil(y) % k;
        /*
        Impossivel pois conversão de tipos causa erro, para funcionar o Math.ceil retorna o tipo double. por isso colocamos w como double.
        */
        return w;
    }

    public static float Ex2_d(int i, float x, float y)
    {
        float n = (int) x/y * i/2;
        /*
        Impossivel pois conversão de tipos causa erro, para funcionar o x/y deveria retorna o tipo float. por isso colocamos n como float.
        */
        return n;
    }

    public static double Ex2_e(int i, int j, int k)
    {
        double x = Math.sqrt(i*i - 4*j*k);
        return x;
        /*
        Impossivel pois conversão de tipos causa erro, para funcionar o Math.sqrt retorna o tipo double. por isso colocamos n como double.
        */
    }

    public static int Ex2_f(int i, int j, int n)
    {
        int m = n+i*j;
        return m;
    }

    public static float Ex2_g(int i, int j, int k, float x, float y)
    {
        float n = k / (j*i) * x+y;
        return n; 
        /*
        Impossivel pois conversão de tipos causa erro, para funcionar o x+y retorna o tipo fkoat. por isso colocamos n como float.
        */
    }

    public static int Ex2_h(int i)
    {
        i=i+1;
        return i;
    }

    /*
    public static float Ex2_i(int i, float x)
    {
        float w = float(x+i);
        return w;
        
        A função float(algo) é inexistente, por isso ele pede por uma classe.
        
    }
    */

    public static float Ex2_j(int i, int j, float x, float y)
    {
        x=x/i/y/j;
        return x;
    }


    public static void main(String[] args)
    {
        int m, n, i=3, j=4, k=5;
        float v,w,x=34.5f,y=12.25f;
        








    }
}