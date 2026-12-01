CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -Wpedantic -O2

atividade03: atividade03.c ibge_api.h libibge.so
	$(CC) $(CFLAGS) atividade03.c -L. -libge -Wl,-rpath,'$$ORIGIN' -lm -o atividade03

clean:
	rm -f atividade03 rota_tsp.csv rota_tsp.html
