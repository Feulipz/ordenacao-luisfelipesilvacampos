CC = gcc
WARN = -Wall -Wextra -std=c11
CFLAGS = $(WARN) -O2
DEPFLAGS = -MMD -MP
GCOV_FLAGS = --coverage -g -O0
PROFILE_FLAGS = -pg -g -O0

# Parâmetros do profiling: make profile N=50000 ALG=bubble
N ?= 50000
ALG ?=

ALG_SRCS = src/basicos/bubble.c src/basicos/selection.c src/basicos/insertion.c \
           src/avancados/merge.c src/avancados/quick.c src/avancados/heap.c
SRCS = src/main.c $(ALG_SRCS)
TEST_SRCS = tests/test_basic.c $(ALG_SRCS)
BENCH_SRCS = src/bench.c $(ALG_SRCS)

OBJS = $(SRCS:.c=.o)
TEST_OBJS = $(TEST_SRCS:.c=.o)
BENCH_OBJS = $(BENCH_SRCS:.c=.o)
ALL_OBJS = $(sort $(OBJS) $(TEST_OBJS) $(BENCH_OBJS))

TARGET = sort_main
TEST_TARGET = test_basic
BENCH_TARGET = bench_sort

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(TEST_TARGET): $(TEST_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BENCH_TARGET): $(BENCH_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

test: $(TEST_TARGET)
	./$(TEST_TARGET)

# Benchmark: gera a tabela de tempos, comparações e trocas em CSV
bench: $(BENCH_TARGET)
	./$(BENCH_TARGET) > docs/resultados.csv
	@echo "Resultados gravados em docs/resultados.csv"

# Cobertura: recompila tudo sem otimização e com instrumentação (CFLAGS substituído).
# Ao final, remove os objetos instrumentados para não contaminar o próximo 'make'.
coverage: CFLAGS = $(WARN) $(GCOV_FLAGS)
coverage: clean test
	@mkdir -p docs/gcov
	( gcov -o src/basicos src/basicos/*.c; gcov -o src/avancados src/avancados/*.c ) | tee docs/gcov/resumo.txt
	mv *.gcov docs/gcov/
	rm -f $(ALL_OBJS) $(ALL_OBJS:.o=.d) $(TEST_TARGET)
	find . \( -name '*.gcda' -o -name '*.gcno' \) -delete
	@echo "Relatórios .gcov e resumo em docs/gcov/"

# Profiling: compila direto das fontes, só com -O0 (sem o -O2 de CFLAGS)
profile:
	$(CC) $(WARN) $(PROFILE_FLAGS) -o sort_profile $(SRCS)
	./sort_profile $(N) $(ALG)
	gprof sort_profile gmon.out > docs/perfil_bruto.txt
	@echo "Profiling gerado em docs/perfil_bruto.txt (veja a seção 'Flat profile')"

# Análise estática
cppcheck:
	cppcheck --enable=warning,style,performance,portability --std=c11 \
    	--inline-suppr --suppress=missingIncludeSystem src tests 2> docs/cppcheck_bruto.txt
	@echo "Resultado em docs/cppcheck_bruto.txt"

clean:
	rm -f $(TARGET) $(TEST_TARGET) $(BENCH_TARGET) sort_profile $(ALL_OBJS) $(ALL_OBJS:.o=.d) *.gcov gmon.out
	find . \( -name '*.gcda' -o -name '*.gcno' \) -delete

.PHONY: all test bench coverage profile cppcheck clean

-include $(ALL_OBJS:.o=.d)