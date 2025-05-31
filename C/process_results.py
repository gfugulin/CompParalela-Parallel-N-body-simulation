import csv
import sys

def process_results():
    try:
        # Lê os resultados do arquivo CSV
        results = []
        with open('resultados.csv', 'r') as f:
            reader = csv.DictReader(f)
            for row in reader:
                if not row['Tempo (s)'] or row['Tempo (s)'].strip() == '':
                    print(f"Erro: Tempo vazio encontrado para {row['Threads']} threads")
                    return
                results.append(row)
        
        if not results:
            print("Erro: Nenhum resultado encontrado no arquivo")
            return
        
        # Encontra o tempo sequencial
        sequencial_time = None
        for row in results:
            if row['Threads'] == '1':
                try:
                    sequencial_time = float(row['Tempo (s)'])
                    break
                except ValueError:
                    print(f"Erro: Tempo inválido encontrado para versão sequencial: {row['Tempo (s)']}")
                    return
        
        if sequencial_time is None:
            print("Erro: Tempo sequencial não encontrado")
            return
        
        # Processa os resultados
        processed_results = []
        for row in results:
            processed_row = row.copy()
            try:
                if row['Threads'] != '1':  # Não calcula speedup para versão sequencial
                    parallel_time = float(row['Tempo (s)'])
                    speedup = sequencial_time / parallel_time
                    efficiency = speedup / float(row['Threads'])
                    processed_row['Speedup'] = f"{speedup:.6f}"
                    processed_row['Eficiencia'] = f"{efficiency:.6f}"
                else:
                    processed_row['Speedup'] = "1.000000"
                    processed_row['Eficiencia'] = "1.000000"
                processed_results.append(processed_row)
            except ValueError as e:
                print(f"Erro ao processar linha para {row['Threads']} threads: {str(e)}")
                return
        
        # Salva os resultados processados
        with open('resultados_processados.csv', 'w', newline='') as f:
            writer = csv.DictWriter(f, fieldnames=['Dataset', 'Tamanho', 'Threads', 'Tempo (s)', 'Speedup', 'Eficiencia'])
            writer.writeheader()
            writer.writerows(processed_results)
        
        print("Resultados processados com sucesso!")
        print("Arquivo 'resultados_processados.csv' gerado.")
        
    except Exception as e:
        print(f"Erro inesperado: {str(e)}")
        sys.exit(1)

if __name__ == "__main__":
    process_results() 