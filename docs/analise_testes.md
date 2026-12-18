# Análise dos Testes de Performance - N-Body Simulation

> Historical coursework: these results have not been reproduced in the current environment. The original sequential and parallel programs used different timing methods and implementations, so these measurements do not isolate parallel scaling. The absolute-performance recommendation below conflicts with the reported 16-thread time; do not use it as a general recommendation.

## Resumo dos Testes
Foram realizados 10 testes completos do programa N-Body Simulation, executando tanto a versão sequencial quanto as versões paralelas com diferentes números de threads (2, 4, 6, 8 e 16).

## Análise por Configuração

### 1. Versão Sequencial (1 thread)
- **Tempo médio**: ~1.073 segundos
- **Variação**: 1.049s a 1.103s
- **Observação**: Tempo relativamente estável entre as execuções

### 2. Versão Paralela (2 threads)
- **Tempo médio**: ~0.465 segundos
- **Variação**: 0.448s a 0.486s
- **Speedup médio**: ~2.3x
- **Eficiência média**: ~1.15 (115%)
- **Observação**: Excelente escalabilidade, superando o speedup linear

### 3. Versão Paralela (4 threads)
- **Tempo médio**: ~0.240 segundos
- **Variação**: 0.226s a 0.274s
- **Speedup médio**: ~4.4x
- **Eficiência média**: ~1.10 (110%)
- **Observação**: Mantém boa escalabilidade, ainda acima do linear

### 4. Versão Paralela (6 threads)
- **Tempo médio**: ~0.179 segundos
- **Variação**: 0.169s a 0.193s
- **Speedup médio**: ~5.9x
- **Eficiência média**: ~0.98 (98%)
- **Observação**: Começa a mostrar saturação, mas ainda eficiente

### 5. Versão Paralela (8 threads)
- **Tempo médio**: ~0.165 segundos
- **Variação**: 0.158s a 0.180s
- **Speedup médio**: ~6.4x
- **Eficiência média**: ~0.80 (80%)
- **Observação**: Eficiência começa a cair significativamente

### 6. Versão Paralela (16 threads)
- **Tempo médio**: ~0.139 segundos
- **Variação**: 0.136s a 0.141s
- **Speedup médio**: ~7.8x
- **Eficiência média**: ~0.49 (49%)
- **Observação**: Baixa eficiência, mas ainda com ganho de performance

## Conclusões

1. **Escalabilidade**: O programa mostra excelente escalabilidade até 4 threads, com eficiência acima de 100%
2. **Saturação**: A partir de 6 threads, começa a mostrar saturação, mas ainda mantém ganhos significativos
3. **Performance**: Com 16 threads, a eficiência cai para cerca de 49%, mas ainda proporciona um speedup de ~7.8x
4. **Estabilidade**: Os tempos são consistentes entre as execuções, indicando boa estabilidade
5. **Ponto Ótimo**: O ponto ótimo de threads parece estar entre 4 e 6, onde se mantém boa eficiência com ganhos significativos de performance

## Recomendações

1. **Eficiência**: Para melhor eficiência, usar 4 threads
2. **Performance**: Para melhor performance absoluta, usar 8 threads
3. **Uso de Recursos**: Evitar usar 16 threads a menos que seja necessário maximizar a performance a qualquer custo

## Observações Finais

Os resultados mostram que o programa se beneficia bem da paralelização, mas tem um limite natural de escalabilidade, o que é esperado devido a overheads de comunicação e sincronização entre threads. A escolha do número ideal de threads deve considerar o equilíbrio entre performance e eficiência, dependendo dos requisitos específicos da aplicação.
