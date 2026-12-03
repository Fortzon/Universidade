import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.HashSet;
import java.util.List;
import java.util.Scanner;
import java.util.Set;

class InvalidGuessException extends Exception {
    public InvalidGuessException(String message) {
        super(message);
    }
}

public class Fermi {
    private final List<Integer> key;
    private static final int KEY_SIZE = 3;

    public Fermi() {
        List<Integer> validDigits = new ArrayList<>();
        for (int i = 0; i <= 9; i++) {
            validDigits.add(i);
        }
        
        Collections.shuffle(validDigits);
        this.key = new ArrayList<>(validDigits.subList(0, KEY_SIZE));
    }

    public Fermi(List<Integer> definedKey) throws InvalidGuessException {
        validateList(definedKey);
        this.key = new ArrayList<>(definedKey);
    }

    private void validateList(List<Integer> list) throws InvalidGuessException {
        if (list == null || list.size() != KEY_SIZE) {
            throw new InvalidGuessException("O palpite deve conter exatamente " + KEY_SIZE + " dígitos.");
        }

        Set<Integer> noDuplicates = new HashSet<>(list);
        if (noDuplicates.size() != KEY_SIZE) {
            throw new InvalidGuessException("Os dígitos não podem ser repetidos.");
        }

        for (Integer num : list) {
            if (num < 0 || num > 9) {
                throw new InvalidGuessException("Os valores devem estar entre 0 e 9.");
            }
        }
    }

    public List<String> checkGuess(List<Integer> guess) throws InvalidGuessException {
        validateList(guess);

        List<String> answer = new ArrayList<>();

        for (int i = 0; i < KEY_SIZE; i++) {
            int currentDigit = guess.get(i);

            if (currentDigit == key.get(i)) {
                answer.add("Fermi"); // Valor e posição corretos
            } else if (key.contains(currentDigit)) {
                answer.add("Pico");  // Valor correto, posição errada
            } else {
                answer.add("Nano");  // Valor não existe na chave
            }
        }

        return answer;
    }

    public boolean won(List<String> answer) {
        for (String hint : answer) {
            if (!hint.equals("Fermi")) {
                return false;
            }
        }
        return true;
    }

    public static void main(String[] args) {
        try {
            // --- TESTE COM OS EXEMPLOS DO ENUNCIADO ---
            System.out.println("--- Teste dos Exemplos [6, 5, 8] ---");
            Fermi test = new Fermi(Arrays.asList(6, 5, 8));
            
            System.out.println("[1, 2, 5] -> " + test.checkGuess(Arrays.asList(1, 2, 5)));
            System.out.println("[8, 5, 3] -> " + test.checkGuess(Arrays.asList(8, 5, 3)));
            System.out.println("[5, 8, 6] -> " + test.checkGuess(Arrays.asList(5, 8, 6)));
            System.out.println("--------------------------------------\n");

            // --- JOGO INTERATIVO COM CHAVE ALEATÓRIA ---
            Fermi game = new Fermi();
            Scanner scanner = new Scanner(System.in);
            int tries = 0;

            System.out.println("Bem-vindo ao Jogo de Fermi!");
            System.out.println("Tente adivinhar os 3 dígitos distintos (0 a 9) separados por espaço.");

            while (true) {
                System.out.print("\nSeu palpite: ");
                try {
                    List<Integer> guess = new ArrayList<>();
                    for (int i = 0; i < KEY_SIZE; i++) {
                        if (!scanner.hasNextInt()) {
                            scanner.next(); // Limpa entrada inválida
                            throw new InvalidGuessException("Por favor, insira apenas números inteiros.");
                        }
                        guess.add(scanner.nextInt());
                    }

                    List<String> resultado = game.checkGuess(guess);
                    tries++;
                    System.out.println("Answer: " + resultado);

                    if (game.won(resultado)) {
                        System.out.println("Parabéns! Você acertou a chave em " + tries + " tentativa(s)!");
                        break;
                    }

                } catch (InvalidGuessException e) {
                    System.out.println("Erro na jogada: " + e.getMessage());
                    scanner.nextLine(); // Limpa o resto da linha do scanner
                }
            }
            scanner.close();

        } catch (InvalidGuessException e) {
            System.out.println("Erro ao iniciar o jogo: " + e.getMessage());
        }
    }
}