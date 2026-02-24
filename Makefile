TARGET=packviz
SRC=lib/ini.c lib/strmap.c src/utils/memory.c src/utils/io.c src/utils/zip.c src/utils/ip_trie.c src/utils/csv_parser.c src/download.c src/read_csv.c src/main.c


$(TARGET): $(SRC)
	mkdir -p ./data
	gcc $(SRC) -lcurl -lssl -lcrypto -lzip -o $(TARGET)
	sudo setcap cap_net_raw+eip packviz

debug: $(SRC)
	gcc $(SRC) -g -lcurl -lssl -lcrypto -lzip -o debug
