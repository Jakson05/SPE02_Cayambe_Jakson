
# Planificación de procesos SJF no apropiativa

## Descripción
Este programa implementa el algoritmo de planificación SJF (Shortest Job First) no apropiativo en lenguaje C.

El algoritmo selecciona, entre los procesos que ya llegaron, aquel que tiene la ráfaga de CPU más corta. Una vez iniciado, el proceso termina su ejecución antes de seleccionar otro.

## Características
- Permite ingresar entre 1 y 10 procesos.
- Solicita el tiempo de llegada y la ráfaga de CPU.
- Calcula los tiempos de inicio y finalización.
- Calcula los tiempos de retorno, espera y respuesta.
- Presenta los promedios de retorno, espera y respuesta.
- Valida los datos ingresados.

## Requisitos
- GCC
- Terminal Linux

## Compilación
```bash
gcc -Wall -Wextra sjf.c -o sjf
```

## Ejecución
```bash
./sjf
```

## Fórmulas utilizadas
- Tiempo de retorno = Tiempo de finalización - Tiempo de llegada.
- Tiempo de espera = Tiempo de retorno - Ráfaga de CPU.
- Tiempo de respuesta = Tiempo de inicio - Tiempo de llegada.


