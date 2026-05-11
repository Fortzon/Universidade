#include <stdlib.h>
#include <stdio.h>

int sucessor(int num)
{
    int nextNum = num + 1;
    return nextNum;
}

int squareSucessor(int num)
{
    int nextNum = sucessor(num);
    return (nextNum * nextNum);
}

int carVelocity(int seconds, int startingVelocity)
{
    int carVelocityVal = startingVelocity + (1 * seconds);
    return carVelocityVal;
}

float carPosition(int seconds, int startingVelocity, int startingPosition)
{
    float carPositionVal = startingPosition + startingVelocity * seconds + 0.5 * 1 * (seconds*seconds);
    return carPositionVal;
}

int main(){
    int num, velocity, seconds, position;

    printf("Insira um número para ser visualizar o seu sucessor\n");

    scanf("%d", &num);

    printf("%d\n", squareSucessor(num));

    printf("Insira a velocidade inicial e o tempo para saber a velocidade atual\n");

    scanf("%d %d", &velocity, &seconds);

    printf("%d\n", carVelocity(seconds, velocity));

    printf("Insira a velocidade inicial, posição inicial e o tempo para saber a velocidade atual\n");

    scanf("%d %d %d", &velocity, &position, &seconds);

    printf("%f\n", carPosition(seconds, velocity, position));

    return 0;
}