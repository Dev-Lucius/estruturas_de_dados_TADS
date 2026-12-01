CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined

SRCS := bloco1_memoria.c bloco2_rastreamento.c bloco3_estruturas.c bloco4_algoritmos.c
BINS := $(SRCS:.c=)

.PHONY: all test clean

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

test: all
	@for bin in $(BINS); do \
		echo "=== Executando ./$$bin ==="; \
		./$$bin || exit 1; \
		echo ""; \
	done

clean:
	rm -f $(BINS)
