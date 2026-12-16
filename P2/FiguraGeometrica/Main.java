package P2.FiguraGeometrica;

import java.util.ArrayList;
import java.util.Collections;

public class Main {
    public static void main()
    {
        ArrayList<FiguraGeometrica> figuras = new ArrayList<>();
        
        figuras.add(new Circulo(3.0));
        figuras.add(new Quadrado(5.0));
        figuras.add(new Retangulo(5.0,3.0));
        figuras.add(new Triangulo(3.0, 4.0, 6.0));

        System.out.println("Lista inicial:");
        for(FiguraGeometrica f : figuras)
        {
            System.out.println(" " + f);
        }

        if(!figuras.isEmpty())
        {
            FiguraGeometrica menor = Collections.min(figuras);
            FiguraGeometrica maior = Collections.max(figuras);

            System.out.println("Menor figura: " + menor);
            System.out.println("Maior figura: " + maior);

            figuras.remove(menor);
            figuras.remove(maior);
        }

        System.out.println("Lista após remover a menor e a maior:");
        for(FiguraGeometrica f : figuras)
        {
            System.out.println(" " + f);
        }
    }
}
