#include <stdio.h>

int main()
{
int seconds, minutes, hours, days;

printf("Insira um número de segundos porfavor\n");
scanf("%d", &seconds);

days = seconds / 86400;
seconds -= days*86400;
hours = seconds / 3600;
seconds -= hours*3600;
minutes = seconds / 60;
seconds -= minutes*60;

printf("O número de segundos colocados é equivalente a: \n");
printf("Dias: %d\n", days);
printf("Horas: %d\n", hours);
printf("Minutos: %d\n", minutes);
printf("Segundos: %d\n", seconds);

return 0;
}