# Uso de Ferramentas de IA no Projeto

## Ferramentas Utilizadas
- [ ] ChatGPT
- [ ] GitHub Copilot
- [x] Claude
- [ ] Gemini
- [ ] Outra: _______________

## Como Usamos (exemplos reais)
| Prompt / Solicitação | O que a IA gerou | O que adaptamos/validamos |
|----------------------|------------------|---------------------------|
| "Me explique o que é a atividade" | Resumo da especificação: algoritmos, testes, ferramentas, vídeo e avaliação | Li o enunciado original e conferi os pontos |
| Dúvidas sobre Git, GitHub, WSL e VS Code | Passo a passo de instalação, criação do repositório, commits e push | Segui os passos; resolvi com a IA erros como Ubuntu não instalado, arquivo em pasta errada e `.vscode/` no commit |
| "Demonstre como seria a primeira função simples e os testes" | Exemplo do Bubble Sort com `metricas.h` e testes comentados | Estudei linha por linha para entender
| "Analise meus códigos para avaliar se atendem o que foi solicitado na atividade" | Analise dos 6 algoritmos e dos testes | Comparei as sugestões com meu material e encontrei erros nos códigos. Optei por implementar os ajustes do Claude |
| Pedidos do `main.c`, `ordenacao.h` e `bench.c` | Como funcionar o código dos três arquivos | Compilei com o Makefile, rodei `./sort_main` e `make bench` no meu computador |
| Interpretação do gcov, gprof e cppcheck | Explicação das saídas (ex.: linhas `#####` do merge, chamadas de `peneirar`) | Rodei as ferramentas no meu computador e conferi os números nos meus arquivos |

## Validação & Domínio
- [x] Compilamos e rodamos todo código gerado ou sugerido
- [x] Todos conseguem explicar o funcionamento de cada algoritmo em 2 minutos
- [x] Não submetemos blocos inteiros sem revisão linha a linha

## Reflexão Final (3-5 linhas)
A atividade de fato foi mais complexa do que eu imaginava, mesmo com o uso do Claude Code. Ainda mais que eu imaginava que a atividade era pro dia 5 e estava me organizando para isso, então ao final tive que commitar tudo rápido e em cima da hora, então sem auxílio do Claude seria inviável.