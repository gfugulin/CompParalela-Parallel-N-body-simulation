# Resultados dos Testes de Performance

## Configuração do Ambiente

- **Sistema Operacional**: Windows 10
- **Processador**: [Adicionar informações do processador]
- **Compilador**: GCC
- **Flags de Compilação**: -O3 -Wall -std=gnu11 -lm -fopenmp

## Metodologia

Os testes foram realizados utilizando o dataset `dataset_4096` com 4.096 corpos. Para cada configuração, foram executadas 5 iterações e o tempo médio foi registrado.

### Métricas Coletadas

- **Tempo de Execução**: Tempo total de execução em segundos
- **Speedup**: Razão entre o tempo da versão sequencial e o tempo da versão paralela
- **Eficiência**: Speedup dividido pelo número de threads

## Resultados

### Tabela de Resultados

| Tamanho | Threads | Tempo (s) | Speedup | Eficiência |
|---------|---------|-----------|---------|------------|
| 4096    | 1       | [Tempo]   | 1.00    | 1.00       |
| 4096    | 2       | [Tempo]   | [Speedup]| [Eficiência]|
| 4096    | 4       | [Tempo]   | [Speedup]| [Eficiência]|
| 4096    | 8       | [Tempo]   | [Speedup]| [Eficiência]|
| 4096    | 16      | [Tempo]   | [Speedup]| [Eficiência]|

### Gráficos

[Adicionar gráficos após a execução dos testes]

## Análise dos Resultados

### Speedup

[Adicionar análise do speedup após a execução dos testes]

### Eficiência

[Adicionar análise da eficiência após a execução dos testes]

### Escalabilidade

[Adicionar análise da escalabilidade após a execução dos testes]

## Conclusões

[Adicionar conclusões após a execução dos testes]

## Limitações e Melhorias Futuras

[Adicionar limitações e sugestões de melhorias após a execução dos testes] 