
#include <stdio.h>

#define MAX_PROCESOS 10

int main(void)
{
    int n;
    int llegada[MAX_PROCESOS];
    int rafaga[MAX_PROCESOS];
    int inicio[MAX_PROCESOS];
    int finalizacion[MAX_PROCESOS];
    int retorno[MAX_PROCESOS];
    int espera[MAX_PROCESOS];
    int respuesta[MAX_PROCESOS];
    int terminado[MAX_PROCESOS] = {0};

    int tiempo = 0;
    int completados = 0;
    int proceso;
    int i;

    float sumaRetorno = 0;
    float sumaEspera = 0;
    float sumaRespuesta = 0;

    printf(" PLANIFICACION SJF NO APROPIATIVA\n");

    printf("Numero de procesos (1-%d): ", MAX_PROCESOS);

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_PROCESOS)
    {
        printf("Error: numero de procesos no valido.\n");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nProceso P%d\n", i + 1);

        printf("Tiempo de llegada: ");
        if (scanf("%d", &llegada[i]) != 1 || llegada[i] < 0)
        {
            printf("Error: tiempo de llegada no valido.\n");
            return 1;
        }

        printf("Rafaga de CPU: ");
        if (scanf("%d", &rafaga[i]) != 1 || rafaga[i] <= 0)
        {
            printf("Error: rafaga de CPU no valida.\n");
            return 1;
        }
    }

    while (completados < n)
    {
        proceso = -1;

        for (i = 0; i < n; i++)
        {
            if (terminado[i] == 0 && llegada[i] <= tiempo)
            {
                if (proceso == -1 ||
                    rafaga[i] < rafaga[proceso] ||
                    (rafaga[i] == rafaga[proceso] &&
                     llegada[i] < llegada[proceso]))
                {
                    proceso = i;
                }
            }
        }

        if (proceso == -1)
        {
            int siguienteLlegada = -1;

            for (i = 0; i < n; i++)
            {
                if (terminado[i] == 0)
                {
                    if (siguienteLlegada == -1 ||
                        llegada[i] < siguienteLlegada)
                    {
                        siguienteLlegada = llegada[i];
                    }
                }
            }

            tiempo = siguienteLlegada;
        }
        else
        {
            inicio[proceso] = tiempo;
            finalizacion[proceso] = tiempo + rafaga[proceso];

            retorno[proceso] =
                finalizacion[proceso] - llegada[proceso];

            espera[proceso] =
                retorno[proceso] - rafaga[proceso];

            respuesta[proceso] =
                inicio[proceso] - llegada[proceso];

            tiempo = finalizacion[proceso];
            terminado[proceso] = 1;
            completados++;
        }
    }

    printf("\nRESULTADOS SJF\n");

    printf("Proceso\tLlegada\tRafaga\tInicio\tFin\tRetorno\tEspera\tRespuesta\n");

    for (i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1,
               llegada[i],
               rafaga[i],
               inicio[i],
               finalizacion[i],
               retorno[i],
               espera[i],
               respuesta[i]);

        sumaRetorno += retorno[i];
        sumaEspera += espera[i];
        sumaRespuesta += respuesta[i];
    }

    printf("\nPROMEDIOS");
    printf("Tiempo promedio de retorno: %.2f\n",
           sumaRetorno / n);
    printf("Tiempo promedio de espera: %.2f\n",
           sumaEspera / n);
    printf("Tiempo promedio de respuesta: %.2f\n",
           sumaRespuesta / n);

    return 0;
}

