TARGET=packviz
SRC=lib/ini.c lib/strmap.c src/download.c src/main.c


$(TARGET): $(SRC)
	mkdir -p ./data
	gcc $(SRC) -lcurl -lssl -lcrypto -o $(TARGET)

debug: $(SRC)
	gcc $(SRC) -g -lcurl -lssl -lcrypto -o debug
