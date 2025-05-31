@echo off
setlocal EnableDelayedExpansion

echo Executando testes de performance...
echo.

REM Cria o arquivo CSV com cabeçalhos
echo Dataset,Tamanho,Threads,Tempo (s)> resultados.csv

REM Teste com dataset_4096
echo Testando com dataset_4096...
echo.

REM Versão sequencial
echo Executando versão sequencial...
cmd /c "nbody.exe < dataset_4096 > saida_sequencial_4096.bin 2> temp_sequencial.txt"
type temp_sequencial.txt
for /f "tokens=4" %%a in ('type temp_sequencial.txt ^| findstr "Tempo"') do (
    set tempo_sequencial=%%a
    if not "!tempo_sequencial!"=="" (
        echo 4096,4096,1,!tempo_sequencial!>>resultados.csv
        goto :sequencial_ok
    )
)
echo Erro: Tempo sequencial não capturado
exit /b 1
:sequencial_ok
echo Versão sequencial concluída com sucesso
echo.

REM Versão paralela com diferentes números de threads
for %%t in (2 4 6 8 16) do (
    echo Executando com %%t threads...
    cmd /c "nbody_parallel.exe %%t < dataset_4096 > saida_parallel_4096_%%t.bin 2> temp_parallel.txt"
    type temp_parallel.txt
    set "tempo_parallel="
    for /f "tokens=4" %%a in ('type temp_parallel.txt ^| findstr "Tempo"') do (
        set tempo_parallel=%%a
    )
    if not "!tempo_parallel!"=="" (
        echo 4096,4096,%%t,!tempo_parallel!>>resultados.csv
        echo Versão com %%t threads concluída com sucesso
    ) else (
        echo Erro: Tempo para %%t threads não capturado
        exit /b 1
    )
    echo.
)

REM Limpa arquivos temporários
del temp_sequencial.txt
del temp_parallel.txt

REM Processa os resultados com Python
python process_results.py

echo Testes concluídos!
echo Resultados salvos em resultados_processados.csv 