# Estratégias de Paralelização - N-Body Simulation

## 1. Estratégias Implementadas

### 1.1 Paralelização Básica com OpenMP
- Uso de `#pragma omp parallel for` para distribuir o trabalho entre threads
- Paralelização do loop principal de cálculo de forças
- Paralelização do loop de atualização de posições
- Configuração flexível do número de threads via linha de comando

### 1.2 Otimização de Estrutura de Dados
- Separação de posições e velocidades em arrays distintos
- Arrays contíguos para melhor localidade de cache
- Alinhamento de memória (64 bytes) para otimização de cache
- Estrutura `BodyArray` otimizada para acesso à memória

### 1.3 Tiling/Blocking
- Divisão do espaço de cálculo em blocos de 32x32
- Implementação de `#pragma omp for collapse(2)`
- Uso de `schedule(dynamic)` para melhor balanceamento de carga
- Redução de acessos à memória através de blocos

### 1.4 Aproveitamento da Simetria
- Implementação da propriedade Fij = -Fji
- Redução do número de cálculos pela metade
- Arrays privados por thread para acumulação de forças
- Seção crítica apenas para atualização final de velocidades

### 1.5 Otimizações de Memória
- Arrays alinhados para melhor performance
- Arrays privados por thread para evitar contenção
- Gerenciamento eficiente de memória
- Liberação adequada de recursos

### 1.6 Vetorização
- Uso de `#pragma omp parallel for simd`
- Otimização para instruções SIMD
- Melhor utilização das unidades de processamento vetorial

## 2. Identificação dos Grãos de Paralelização

### 2.1 Análise do Código Sequencial
O código sequencial possui dois principais pontos de paralelização:

1. **Cálculo de Forças (body_force)**:
   ```c
   for (int i = 0; i < n; ++i) {
     for (int j = 0; j < n; j++) {
       // Cálculo de forças entre partículas i e j
     }
   }
   ```
   - Complexidade: O(n²)
   - Dependências: Cada partícula i depende de todas as outras j
   - Granularidade: Fina (cálculo por partícula)

2. **Atualização de Posições**:
   ```c
   for (int i = 0; i < n; i++) {
     bodies[i].x += bodies[i].vx * DT;
     bodies[i].y += bodies[i].vy * DT;
     bodies[i].z += bodies[i].vz * DT;
   }
   ```
   - Complexidade: O(n)
   - Dependências: Independente entre partículas
   - Granularidade: Fina (atualização por partícula)

### 2.2 Identificação dos Grãos

#### 2.2.1 Grão 1: Cálculo de Forças
- **Tamanho**: Bloco de 32x32 partículas
- **Justificativa**: 
  - Balanceamento entre overhead de threads e trabalho útil
  - Melhor localidade de cache
  - Redução de sincronização
- **Implementação**: 
  ```c
  #pragma omp for collapse(2) schedule(dynamic, BLOCK_SIZE)
  for (int i = 0; i < n; i += BLOCK_SIZE) {
    for (int j = 0; j < n; j += BLOCK_SIZE) {
      // Processamento do bloco
    }
  }
  ```

#### 2.2.2 Grão 2: Atualização de Posições
- **Tamanho**: Conjunto de partículas
- **Justificativa**:
  - Operações independentes
  - Baixo overhead de sincronização
  - Fácil vetorização
- **Implementação**:
  ```c
  #pragma omp parallel for simd
  for (int i = 0; i < n; i++) {
    // Atualização de posições
  }
  ```

### 2.3 Análise de Granularidade

#### 2.3.1 Fatores Considerados
1. **Overhead de Threads**:
   - Criação e destruição de threads
   - Sincronização entre threads
   - Gerenciamento de memória compartilhada

2. **Balanceamento de Carga**:
   - Distribuição uniforme do trabalho
   - Adaptação a diferentes arquiteturas
   - Minimização de idle time

3. **Localidade de Cache**:
   - Acesso contíguo à memória
   - Reutilização de dados
   - Minimização de cache misses

#### 2.3.2 Decisões de Granularidade
1. **Cálculo de Forças**:
   - Grão maior (32x32) para reduzir overhead
   - Schedule dinâmico para melhor balanceamento
   - Arrays privados para evitar contenção

2. **Atualização de Posições**:
   - Grão menor para maior paralelismo
   - Vetorização para melhor performance
   - Sem necessidade de sincronização complexa

### 2.4 Trade-offs Considerados
1. **Granularidade vs Overhead**:
   - Grãos muito pequenos: alto overhead
   - Grãos muito grandes: baixo paralelismo
   - Solução: tamanho adaptativo baseado no problema

2. **Sincronização vs Independência**:
   - Mínima sincronização possível
   - Uso de arrays privados
   - Seções críticas apenas quando necessário

3. **Cache vs Paralelismo**:
   - Otimização de acesso à memória
   - Balanceamento entre localidade e paralelismo
   - Uso de técnicas de blocking

## 3. Vantagens das Estratégias

### 3.1 Performance
- Melhor utilização do cache
- Redução de contenção de memória
- Balanceamento de carga eficiente
- Menor overhead de sincronização

### 3.2 Escalabilidade
- Bom speedup com aumento do número de threads
- Adaptabilidade a diferentes arquiteturas
- Flexibilidade na configuração de threads

### 3.3 Manutenibilidade
- Código organizado e modular
- Separação clara de responsabilidades
- Fácil adaptação para diferentes casos de uso

## 4. Considerações Técnicas

### 4.1 Dependências
- OpenMP para paralelização
- Alinhamento de memória para otimização
- Compatibilidade com diferentes compiladores

### 4.2 Limitações
- Overhead de criação de threads
- Necessidade de sincronização em pontos críticos
- Dependência da arquitetura do hardware

### 4.3 Possíveis Melhorias
- Ajuste dinâmico do tamanho do bloco
- Otimização adicional para diferentes arquiteturas
- Implementação de técnicas de redução de precisão

## 5. Resultados Esperados

### 5.1 Speedup
- Speedup mínimo de 2x com 4 threads
- Escalabilidade linear até o limite de threads disponíveis
- Performance consistente em diferentes tamanhos de entrada

### 5.2 Eficiência
- Alta eficiência na utilização dos recursos
- Baixo overhead de comunicação
- Boa localidade de cache

## 6. Referências

1. OpenMP Architecture Review Board. "OpenMP Application Programming Interface." Version 5.0, 2018.
2. Grama, A., Gupta, A., Karypis, G., Kumar, V. "Introduction to Parallel Computing." Addison-Wesley, 2003.
3. Herlihy, M., Shavit, N. "The Art of Multiprocessor Programming." Morgan Kaufmann, 2008.
4. Patterson, D.A., Hennessy, J.L. "Computer Architecture: A Quantitative Approach." Morgan Kaufmann, 2017. 