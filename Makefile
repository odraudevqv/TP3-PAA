# EXECUTAR:
# Linux/Mac: make
# Windows: mingw32-make


CC = gcc
CFLAGS = -Wall -Iheaders   # -Iheaders: acha os .h sem precisar do caminho completo

EXEC = programa
OBJS = obj/main.o obj/boyer-moore.o

# se adicionar um novo .c (ex: src/rabin-karp.c), so acrescentar aqui:
# OBJS = obj/main.o obj/boyer-moore.o obj/rabin-karp.o

all: obj $(EXEC)

# cria a pasta obj caso ela ainda nao exista
obj:
	mkdir -p obj

$(EXEC): $(OBJS)
	$(CC) $(OBJS) -o $(EXEC)

obj/main.o: main.c
	$(CC) $(CFLAGS) -c main.c -o obj/main.o

obj/boyer-moore.o: src/boyer-moore.c
	$(CC) $(CFLAGS) -c src/boyer-moore.c -o obj/boyer-moore.o

# para cada novo .c, copiar o padrao acima trocando os nomes, exemplo:
# obj/rabin-karp.o: src/rabin-karp.c
# 	$(CC) $(CFLAGS) -c src/rabin-karp.c -o obj/rabin-karp.o

# compila (se precisar) e ja executa o programa
run: all
	./$(EXEC)

clean:
	rm -f $(EXEC) obj/*.o