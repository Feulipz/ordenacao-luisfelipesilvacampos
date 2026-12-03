# Análise Estática (cppcheck)

Comando: `make cppcheck`
(`cppcheck --enable=warning,style,performance,portability --std=c11
--inline-suppr --suppress=missingIncludeSystem src tests`).
Saída bruta em `docs/cppcheck_bruto.txt`.

## Resultado
O cppcheck analisou os 9 arquivos de `src/` e `tests/` e não apontou
nenhum erro (error), aviso (warning) ou problema de estilo, desempenho
ou portabilidade. Por isso o arquivo `cppcheck_bruto.txt` está vazio.

## O que foi corrigido
Nada precisou ser corrigido após a análise.

## O que foi mantido (com justificativa)
Nenhum aviso foi mantido ou suprimido.

## Cuidados no código que contribuíram para o resultado
- Verificação do retorno de todos os `malloc` (merge.c, main.c, bench.c,
  test_basic.c) e `free` correspondente antes de retornar.
- Funções auxiliares declaradas como `static`, limitando o escopo ao arquivo.
- Parâmetros que não são modificados declarados como `const`
  (ex.: `estaOrdenado(const int v[], int n)`).
- Validação dos argumentos de linha de comando no `main.c` com `strtol`,
  rejeitando entradas como `abc` ou valores negativos.
- Cálculo do meio como `ini + (fim - ini) / 2`, que evita overflow de inteiro.