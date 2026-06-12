/*
 * Trabalho Prático 4 – Heurísticas para Knapsack
 * Grupo: [Nomes]
 * Data: 15/06/2026
 * Disciplina: AEDS 3
 * 
 * Compilar: gcc -O2 -o tp4 main.c -lm
 * Executar: ./tp4 knapsack_instancia_100.txt
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// ========================== ESTRUTURAS GLOBAIS ==========================

typedef struct {
    int n;          // número de itens
    int capacity;   // capacidade da mochila
    int *w;         // pesos
    int *v;         // valores
} Instance;

// ========================== LEITURA DA INSTÂNCIA ==========================

Instance* read_instance(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Erro ao abrir arquivo %s\n", filename);
        return NULL;
    }
    
    Instance *inst = (Instance*)malloc(sizeof(Instance));
    fscanf(f, "%d %d", &inst->n, &inst->capacity);
    
    inst->w = (int*)malloc(inst->n * sizeof(int));
    inst->v = (int*)malloc(inst->n * sizeof(int));
    
    for (int i = 0; i < inst->n; i++) {
        fscanf(f, "%d %d", &inst->w[i], &inst->v[i]);
    }
    
    fclose(f);
    return inst;
}

void free_instance(Instance *inst) {
    if (inst) {
        free(inst->w);
        free(inst->v);
        free(inst);
    }
}

// ========================== FUNÇÕES AUXILIARES ==========================

// Calcula valor total e peso total de uma solução
void evaluate(int *sol, Instance *inst, int *value, int *weight) {
    *value = 0;
    *weight = 0;
    for (int i = 0; i < inst->n; i++) {
        if (sol[i]) {
            *value += inst->v[i];
            *weight += inst->w[i];
        }
    }
}

// Função de fitness com penalidade para soluções inviáveis
// Penalidade = excesso de peso * maior valor por unidade de peso
double fitness(int *sol, Instance *inst) {
    int value, weight;
    evaluate(sol, inst, &value, &weight);
    
    if (weight <= inst->capacity) {
        return (double)value;
    } else {
        // Penalidade proporcional ao excesso
        int max_ratio = 0;
        for (int i = 0; i < inst->n; i++) {
            int ratio = inst->v[i] / (inst->w[i] > 0 ? inst->w[i] : 1);
            if (ratio > max_ratio) max_ratio = ratio;
        }
        double penalty = (weight - inst->capacity) * (max_ratio + 1);
        return (double)value - penalty;
    }
}

// Corrige solução inviável removendo itens até caber
void repair(int *sol, Instance *inst) {
    int weight = 0;
    for (int i = 0; i < inst->n; i++) {
        if (sol[i]) weight += inst->w[i];
    }
    
    while (weight > inst->capacity) {
        // Remove o item com pior relação valor/peso entre os selecionados
        int worst_idx = -1;
        double worst_ratio = 1e9;
        for (int i = 0; i < inst->n; i++) {
            if (sol[i]) {
                double ratio = (double)inst->v[i] / inst->w[i];
                if (ratio < worst_ratio) {
                    worst_ratio = ratio;
                    worst_idx = i;
                }
            }
        }
        if (worst_idx != -1) {
            sol[worst_idx] = 0;
            weight -= inst->w[worst_idx];
        } else break;
    }
}

// ========================== SIMULATED ANNEALING ==========================

typedef struct {
    int *best_sol;
    int best_value;
    double time_spent;
    size_t memory_used;
} SAResult;

// Solução inicial gulosa por densidade valor/peso
void greedy_solution(int *sol, Instance *inst) {
    // Criar lista de índices ordenados por valor/peso decrescente
    int *idx = (int*)malloc(inst->n * sizeof(int));
    double *ratio = (double*)malloc(inst->n * sizeof(double));
    
    for (int i = 0; i < inst->n; i++) {
        idx[i] = i;
        ratio[i] = (double)inst->v[i] / inst->w[i];
    }
    
    // Ordenação simples (bubble sort) - n pequeno/médio
    for (int i = 0; i < inst->n - 1; i++) {
        for (int j = i + 1; j < inst->n; j++) {
            if (ratio[i] < ratio[j]) {
                int tmp_idx = idx[i];
                idx[i] = idx[j];
                idx[j] = tmp_idx;
                double tmp_r = ratio[i];
                ratio[i] = ratio[j];
                ratio[j] = tmp_r;
            }
        }
    }
    
    // Preencher solução gulosa
    for (int i = 0; i < inst->n; i++) sol[i] = 0;
    int current_weight = 0;
    for (int i = 0; i < inst->n; i++) {
        int item = idx[i];
        if (current_weight + inst->w[item] <= inst->capacity) {
            sol[item] = 1;
            current_weight += inst->w[item];
        }
    }
    
    free(idx);
    free(ratio);
}

// Gera vizinho flipando um bit aleatório
void neighbor(int *sol, int *new_sol, int n) {
    memcpy(new_sol, sol, n * sizeof(int));
    int pos = rand() % n;
    new_sol[pos] = 1 - new_sol[pos];
}

SAResult simulated_annealing(Instance *inst) {
    SAResult result;
    clock_t start = clock();
    
    int n = inst->n;
    int *current = (int*)malloc(n * sizeof(int));
    int *best = (int*)malloc(n * sizeof(int));
    int *next = (int*)malloc(n * sizeof(int));
    
    // Solução inicial
    greedy_solution(current, inst);
    memcpy(best, current, n * sizeof(int));
    
    double T0 = 1000.0;
    double T_min = 1e-3;
    double alpha = 0.995;
    int L = 100 * n;  // passos por temperatura
    
    double T = T0;
    double current_fit = fitness(current, inst);
    double best_fit = current_fit;
    
    while (T > T_min) {
        for (int i = 0; i < L; i++) {
            neighbor(current, next, n);
            double next_fit = fitness(next, inst);
            double delta = next_fit - current_fit;
            
            if (delta > 0 || ((double)rand() / RAND_MAX) < exp(delta / T)) {
                memcpy(current, next, n * sizeof(int));
                current_fit = next_fit;
                
                if (current_fit > best_fit) {
                    best_fit = current_fit;
                    memcpy(best, current, n * sizeof(int));
                }
            }
        }
        T *= alpha;
    }
    
    // Correção final e avaliação
    repair(best, inst);
    int value, weight;
    evaluate(best, inst, &value, &weight);
    
    result.best_sol = best;
    result.best_value = value;
    result.time_spent = (double)(clock() - start) / CLOCKS_PER_SEC;
    result.memory_used = (3 * n * sizeof(int)) + sizeof(SAResult);
    
    free(current);
    free(next);
    
    return result;
}

// ========================== ALGORITMO GENÉTICO ==========================

typedef struct {
    int *sol;
    double fit;
} Individual;

typedef struct {
    int *best_sol;
    int best_value;
    double time_spent;
    size_t memory_used;
} GAResult;

// Comparação para qsort (ordem decrescente de fitness)
int compare_fitness(const void *a, const void *b) {
    Individual *ia = (Individual*)a;
    Individual *ib = (Individual*)b;
    if (ia->fit > ib->fit) return -1;
    if (ia->fit < ib->fit) return 1;
    return 0;
}

// Inicialização aleatória com probabilidade p de incluir item
void random_individual(Individual *ind, Instance *inst, double p) {
    ind->sol = (int*)malloc(inst->n * sizeof(int));
    for (int i = 0; i < inst->n; i++) {
        ind->sol[i] = ((double)rand() / RAND_MAX) < p ? 1 : 0;
    }
    repair(ind->sol, inst);
    ind->fit = fitness(ind->sol, inst);
}

// Crossover de um ponto
void crossover(int *p1, int *p2, int *c1, int *c2, int n) {
    int point = rand() % (n - 1) + 1;
    for (int i = 0; i < point; i++) {
        c1[i] = p1[i];
        c2[i] = p2[i];
    }
    for (int i = point; i < n; i++) {
        c1[i] = p2[i];
        c2[i] = p1[i];
    }
}

// Mutação: flip de bit com probabilidade pm
void mutate(int *sol, int n, double pm, Instance *inst) {
    for (int i = 0; i < n; i++) {
        if ((double)rand() / RAND_MAX < pm) {
            sol[i] = 1 - sol[i];
        }
    }
    repair(sol, inst);
}

GAResult genetic_algorithm(Instance *inst) {
    GAResult result;
    clock_t start = clock();
    
    int n = inst->n;
    int pop_size = 100;
    int generations = 500;
    double crossover_prob = 0.9;
    double mutation_prob = 0.01;
    double elite_ratio = 0.1;
    
    // Alocar população
    Individual *pop = (Individual*)malloc(pop_size * sizeof(Individual));
    Individual *new_pop = (Individual*)malloc(pop_size * sizeof(Individual));
    
    // Inicialização híbrida: parte gulosa, parte aleatória
    int greedy_individuals = pop_size / 5;
    for (int i = 0; i < pop_size; i++) {
        if (i < greedy_individuals) {
            pop[i].sol = (int*)malloc(n * sizeof(int));
            greedy_solution(pop[i].sol, inst);
            repair(pop[i].sol, inst);
            pop[i].fit = fitness(pop[i].sol, inst);
        } else {
            random_individual(&pop[i], inst, 0.5);
        }
    }
    
    int *best_global = (int*)malloc(n * sizeof(int));
    int best_global_value = 0;
    
    for (int gen = 0; gen < generations; gen++) {
        // Ordenar população por fitness
        qsort(pop, pop_size, sizeof(Individual), compare_fitness);
        
        // Atualizar melhor global
        int val, w;
        evaluate(pop[0].sol, inst, &val, &w);
        if (val > best_global_value) {
            best_global_value = val;
            memcpy(best_global, pop[0].sol, n * sizeof(int));
        }
        
        // Elitismo
        int elite_count = (int)(pop_size * elite_ratio);
        if (elite_count < 1) elite_count = 1;
        
        for (int i = 0; i < elite_count; i++) {
            new_pop[i].sol = (int*)malloc(n * sizeof(int));
            memcpy(new_pop[i].sol, pop[i].sol, n * sizeof(int));
            new_pop[i].fit = pop[i].fit;
        }
        
        // Gerar resto da população
        int new_idx = elite_count;
        while (new_idx < pop_size) {
            // Seleção por torneio (tamanho 3)
            int p1 = rand() % pop_size;
            int p2 = rand() % pop_size;
            int p3 = rand() % pop_size;
            int parent1 = (pop[p1].fit >= pop[p2].fit && pop[p1].fit >= pop[p3].fit) ? p1 :
                          (pop[p2].fit >= pop[p3].fit) ? p2 : p3;
            
            p1 = rand() % pop_size;
            p2 = rand() % pop_size;
            p3 = rand() % pop_size;
            int parent2 = (pop[p1].fit >= pop[p2].fit && pop[p1].fit >= pop[p3].fit) ? p1 :
                          (pop[p2].fit >= pop[p3].fit) ? p2 : p3;
            
            // Crossover
            int *child1 = (int*)malloc(n * sizeof(int));
            int *child2 = (int*)malloc(n * sizeof(int));
            
            if ((double)rand() / RAND_MAX < crossover_prob) {
                crossover(pop[parent1].sol, pop[parent2].sol, child1, child2, n);
            } else {
                memcpy(child1, pop[parent1].sol, n * sizeof(int));
                memcpy(child2, pop[parent2].sol, n * sizeof(int));
            }
            
            // Mutação
            mutate(child1, n, mutation_prob, inst);
            mutate(child2, n, mutation_prob, inst);
            
            // Avaliar
            double fit1 = fitness(child1, inst);
            double fit2 = fitness(child2, inst);
            
            // Adicionar à nova população
            new_pop[new_idx].sol = child1;
            new_pop[new_idx].fit = fit1;
            new_idx++;
            
            if (new_idx < pop_size) {
                new_pop[new_idx].sol = child2;
                new_pop[new_idx].fit = fit2;
                new_idx++;
            } else {
                free(child2);
            }
        }
        
        // Liberar população antiga
        for (int i = 0; i < pop_size; i++) {
            free(pop[i].sol);
        }
        
        // Trocar populações
        memcpy(pop, new_pop, pop_size * sizeof(Individual));
    }
    
    // Obter melhor solução final
    qsort(pop, pop_size, sizeof(Individual), compare_fitness);
    int final_val, final_w;
    evaluate(pop[0].sol, inst, &final_val, &final_w);
    if (final_val > best_global_value) {
        best_global_value = final_val;
        memcpy(best_global, pop[0].sol, n * sizeof(int));
    }
    
    result.best_sol = best_global;
    result.best_value = best_global_value;
    result.time_spent = (double)(clock() - start) / CLOCKS_PER_SEC;
    result.memory_used = (2 * pop_size * n * sizeof(int)) + (pop_size * sizeof(Individual)) + sizeof(GAResult);
    
    // Liberar memória
    for (int i = 0; i < pop_size; i++) {
        free(pop[i].sol);
        free(new_pop[i].sol);
    }
    free(pop);
    free(new_pop);
    
    return result;
}

// ========================== FUNÇÃO PRINCIPAL ==========================

void extract_instance_info(const char *filename, char *type, int *size) {
    // Formato esperado: knapsack_<tipo>_<tamanho>.txt
    // Exemplo: knapsack_instancia_100.txt
    sscanf(filename, "knapsack_%[^_]_%d.txt", type, size);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Uso: %s <arquivo_instancia.txt>\n", argv[0]);
        printf("Exemplo: %s knapsack_instancia_100.txt\n", argv[0]);
        return 1;
    }
    
    srand(time(NULL));
    
    char *filename = argv[1];
    char instance_type[100];
    int instance_size;
    extract_instance_info(filename, instance_type, &instance_size);
    
    printf("========================================\n");
    printf("Problema: Knapsack (0/1)\n");
    printf("Instância: %s\n", filename);
    printf("Tipo: %s\n", instance_type);
    printf("Tamanho (n): %d\n", instance_size);
    printf("========================================\n\n");
    
    // Ler instância
    Instance *inst = read_instance(filename);
    if (!inst) {
        return 1;
    }
    
    // Executar Simulated Annealing
    printf("--- SIMULATED ANNEALING ---\n");
    SAResult sa_result = simulated_annealing(inst);
    printf("Valor encontrado: %d\n", sa_result.best_value);
    printf("Tempo de execução: %.4f segundos\n", sa_result.time_spent);
    printf("Memória utilizada (aproximada): %zu bytes\n", sa_result.memory_used);
    
    // Executar Algoritmo Genético
    printf("\n--- ALGORITMO GENÉTICO ---\n");
    GAResult ga_result = genetic_algorithm(inst);
    printf("Valor encontrado: %d\n", ga_result.best_value);
    printf("Tempo de execução: %.4f segundos\n", ga_result.time_spent);
    printf("Memória utilizada (aproximada): %zu bytes\n\n", ga_result.memory_used);
    
    // Comparação final
    printf("--- COMPARAÇÃO ---\n");
    printf("Melhor valor: SA = %d, GA = %d\n", sa_result.best_value, ga_result.best_value);
    printf("Mais rápido: %s\n", (sa_result.time_spent < ga_result.time_spent) ? "SA" : "GA");
    printf("Mais eficiente em memória: %s\n", 
           (sa_result.memory_used < ga_result.memory_used) ? "SA" : "GA");
    
    // Liberar memória
    free(sa_result.best_sol);
    free(ga_result.best_sol);
    free_instance(inst);
    
    return 0;
}