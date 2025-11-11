# Batalha Naval em C - Posicionamento e Habilidades

Projeto em C que implementa uma versão didática do jogo Batalha Naval, dividido em três níveis de complexidade:

- **Nível Novato**: tabuleiro 10x10, posicionamento de 2 navios (1 horizontal, 1 vertical).
- **Nível Aventureiro**: tabuleiro 10x10, posicionamento de 4 navios (2 orthogonais + 2 diagonais).
- **Nível Mestre**: adiciona habilidades especiais (Cone, Cruz, Octaedro) com áreas de efeito e sobreposição no tabuleiro.

## Arquivo principal
- `batalha_naval.c` — código-fonte completo com as três fases integradas e comentários explicativos.

## Como compilar e executar (Windows / Linux / Git Bash)
No terminal, dentro da pasta onde `batalha_naval.c` está salvo:

```bash
gcc batalha_naval.c -o batalha_naval
./batalha_naval
