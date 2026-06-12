# ============================================================================
# Makefile para Trabalho Prático 4 - Heurísticas para Knapsack
# Disciplina: AEDS 3
# Data: 15/06/2026
# ============================================================================

# Compilador e flags
CC = gcc
CFLAGS = -Wall -Wextra -O2 -lm
DEBUG_FLAGS = -Wall -Wextra -g -O0 -lm -DDEBUG

# Nome do executável
TARGET = tp4

# Arquivos fonte e objetos
SRCS = main.c
OBJS = $(SRCS:.c=.o)

# Cores para output (opcional, para make mais bonito)
RED = \033[0;31m
GREEN = \033[0;32m
YELLOW = \033[0;33m
BLUE = \033[0;34m
NC = \033[0m # No Color

# ============================================================================
# Regras principais
# ============================================================================

# Alvo padrão (compilação otimizada)
all: $(TARGET)
	@echo "$(GREEN)Compilação concluída com sucesso!$(NC)"
	@echo "$(BLUE)Executável: $(TARGET)$(NC)"

# Compilação otimizada (padrão para avaliação)
$(TARGET): $(OBJS)
	@echo "$(YELLOW)Linkando objetos...$(NC)"
	$(CC) $(OBJS) -o $(TARGET) $(CFLAGS)
	@echo "$(GREEN)✓ Executável criado: $(TARGET)$(NC)"

# Compilação dos objetos
%.o: %.c
	@echo "$(YELLOW)Compilando $<...$(NC)"
	$(CC) $(CFLAGS) -c $< -o $@

# ============================================================================
# Modo debug (com informações de debug e sem otimização)
# ============================================================================
debug: CFLAGS = $(DEBUG_FLAGS)
debug: clean $(TARGET)
	@echo "$(GREEN)Modo debug ativado!$(NC)"
	@echo "$(BLUE)Execute com gdb: gdb $(TARGET)$(NC)"

# ============================================================================
# Testes com diferentes instâncias
# ============================================================================

# Executa com uma instância específica
run: $(TARGET)
	@echo "$(BLUE)Executando com instância padrão...$(NC)"
	./$(TARGET) knapsack_instancia_100.txt

# Executa com todas as instâncias (se existirem)
run-all: $(TARGET)
	@echo "$(BLUE)Executando todas as instâncias encontradas...$(NC)"
	@for file in knapsack_*.txt; do \
		if [ -f "$$file" ]; then \
			echo "\n$(GREEN)========================================$(NC)"; \
			echo "$(YELLOW)Processando: $$file$(NC)"; \
			echo "$(GREEN)========================================$(NC)"; \
			./$(TARGET) "$$file"; \
			echo ""; \
		fi \
	done

# ============================================================================
# Utilitários
# ============================================================================

# Limpeza dos arquivos gerados
clean:
	@echo "$(YELLOW)Limpando arquivos temporários...$(NC)"
	rm -f $(OBJS) $(TARGET)
	@echo "$(GREEN)✓ Limpeza concluída$(NC)"

# Limpeza completa (inclui logs)
clean-all: clean
	@echo "$(YELLOW)Removendo logs e arquivos temporários...$(NC)"
	rm -f *.log *.out core
	@echo "$(GREEN)✓ Limpeza completa$(NC)"

# ============================================================================
# Informações e ajuda
# ============================================================================

# Mostra ajuda
help:
	@echo "$(BLUE)========================================$(NC)"
	@echo "$(GREEN)Makefile para TP4 - Knapsack Heurísticas$(NC)"
	@echo "$(BLUE)========================================$(NC)"
	@echo ""
	@echo "$(YELLOW)Comandos disponíveis:$(NC)"
	@echo "  make          - Compila versão otimizada (padrão)"
	@echo "  make debug    - Compila versão com debug (gdb)"
	@echo "  make run      - Executa com instância padrão"
	@echo "  make run-all  - Executa com todas as instâncias knapsack_*.txt"
	@echo "  make clean    - Remove objetos e executável"
	@echo "  make clean-all- Remove objetos, executável e logs"
	@echo "  make help     - Mostra esta mensagem de ajuda"
	@echo ""
	@echo "$(YELLOW)Exemplos de uso:$(NC)"
	@echo "  ./$(TARGET) knapsack_instancia_100.txt"
	@echo "  ./$(TARGET) knapsack_aleatoria_500.txt"
	@echo "  ./$(TARGET) knapsack_correlacionada_1000.txt"
	@echo ""

# ============================================================================
# Verificações e dependências
# ============================================================================

# Verifica se há arquivos de instância
check-instances:
	@echo "$(YELLOW)Verificando instâncias disponíveis...$(NC)"
	@count=0; \
	for file in knapsack_*.txt; do \
		if [ -f "$$file" ]; then \
			count=$$((count + 1)); \
			echo "  ✓ $$file"; \
		fi \
	done; \
	if [ $$count -eq 0 ]; then \
		echo "$(RED)Nenhuma instância encontrada!$(NC)"; \
		echo "$(YELLOW}Crie arquivos no formato: knapsack_<tipo>_<tamanho>.txt$(NC)"; \
	else \
		echo "$(GREEN)Total de instâncias encontradas: $$count$(NC)"; \
	fi

# ============================================================================
# Formatação do código (opcional - requer clang-format)
# ============================================================================

format:
	@if command -v clang-format >/dev/null 2>&1; then \
		echo "$(YELLOW)Formatando código...$(NC)"; \
		clang-format -i *.c *.h; \
		echo "$(GREEN)✓ Código formatado$(NC)"; \
	else \
		echo "$(RED)clang-format não instalado. Pule a formatação.$(NC)"; \
	fi

# ============================================================================
# Fim do Makefile
# ============================================================================

.PHONY: all debug run run-all clean clean-all help check-instances format