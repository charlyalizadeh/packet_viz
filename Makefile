TARGET=packviz
SRC=src/main.c


$(TARGET): $(SRC)
	gcc $(SRC) -lcurl -lssl -lcrypto -o $(TARGET)

debug: $(SRC)
	gcc $(SRC) -g -lcurl -lssl -lcrypto -o debug
