// batalha_naval.c
// Projeto: Batalha Naval (Níveis Novato, Aventureiro e Mestre)
// Autor: Felipe Barreto Silva
// Descrição: Simulação do posicionamento de navios em um tabuleiro 10x10,
//            com funcionalidades escalonadas por níveis:
//            - Nível Novato: posiciona 2 navios (1 horizontal, 1 vertical)
//            - Nível Aventureiro: posiciona 4 navios (inclui 2 diagonais)
//            - Nível Mestre: adiciona habilidades (cone, cruz, octaedro) e sobrepõe áreas de efeito

// FUNÇÕES AUXILIARES - usadas em todos os níveis (Novato, Aventureiro e Mestre)

#include <stdio.h>
#include <stdlib.h>  // para usar abs()


#define N 10        // tamanho do tabuleiro (10x10)
#define SHIP_VAL 3  // valor para navio no tabuleiro
#define AOE_VAL 5   // valor para área de efeito (skill)

// Inicializa o tabuleiro com 0 (água)
void init_board(int board[N][N]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            board[i][j] = 0;
}

// Imprime o tabuleiro no console (apenas números: 0,3,5)
void print_board(int board[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Verifica se um conjunto de posições cabe no tabuleiro (retorna 1 se cabe)
int in_bounds(int row, int col) {
    return (row >= 0 && row < N && col >= 0 && col < N);
}

// Verifica se pode posicionar um navio horizontal sem sobreposição
int can_place_horizontal(int board[N][N], int row, int col, int size) {
    if (!in_bounds(row, col) || !in_bounds(row, col + size - 1)) return 0;
    for (int j = col; j < col + size; j++) {
        if (board[row][j] != 0) return 0;
    }
    return 1;
}

// Coloca navio horizontal (assume que can_place_horizontal já foi verificado)
void place_horizontal(int board[N][N], int row, int col, int size) {
    for (int j = col; j < col + size; j++) board[row][j] = SHIP_VAL;
}

// Verifica se pode posicionar um navio vertical sem sobreposição
int can_place_vertical(int board[N][N], int row, int col, int size) {
    if (!in_bounds(row, col) || !in_bounds(row + size - 1, col)) return 0;
    for (int i = row; i < row + size; i++) {
        if (board[i][col] != 0) return 0;
    }
    return 1;
}

// Coloca navio vertical (assume que can_place_vertical já foi verificado)
void place_vertical(int board[N][N], int row, int col, int size) {
    for (int i = row; i < row + size; i++) board[i][col] = SHIP_VAL;
}

// Verifica se pode colocar diagonal (down-right, ou down-left based on dcol)
// drow = +1 always for "down", dcol = +1 (right) or -1 (left)
int can_place_diagonal(int board[N][N], int row, int col, int size, int dcol) {
    int drow = 1;
    int r = row + (size - 1) * drow;
    int c = col + (size - 1) * dcol;
    if (!in_bounds(row, col) || !in_bounds(r, c)) return 0;
    for (int k = 0; k < size; k++) {
        int rr = row + k * drow;
        int cc = col + k * dcol;
        if (!in_bounds(rr, cc)) return 0;
        if (board[rr][cc] != 0) return 0;
    }
    return 1;
}

// Coloca navio diagonal (down-right or down-left)
void place_diagonal(int board[N][N], int row, int col, int size, int dcol) {
    int drow = 1;
    for (int k = 0; k < size; k++) {
        int rr = row + k * drow;
        int cc = col + k * dcol;
        board[rr][cc] = SHIP_VAL;
    }
}

// ========================= NÍVEL NOVATO =========================
void nivel_novato() {
    int board[N][N];
    init_board(board);

    printf("===== NÍVEL NOVATO =====\n");
    printf("Tabuleiro 10x10 inicializado com 0 (agua).\n");

    // Tamanho fixo dos navios
    int ship_size = 3;

    // Coordenadas definidas diretamente no código (exemplo)
    // Navio horizontal: linha 2, coluna 1
    int h_row = 2, h_col = 1;
    // Navio vertical: linha 5, coluna 6
    int v_row = 5, v_col = 6;

    // Valida e posiciona horizontal
    if (can_place_horizontal(board, h_row, h_col, ship_size)) {
        place_horizontal(board, h_row, h_col, ship_size);
        printf("Colocado navio horizontal (tam %d) em (%d,%d).\n", ship_size, h_row, h_col);
    } else {
        printf("Falha ao posicionar navio horizontal em (%d,%d).\n", h_row, h_col);
    }

    // Valida e posiciona vertical
    if (can_place_vertical(board, v_row, v_col, ship_size)) {
        place_vertical(board, v_row, v_col, ship_size);
        printf("Colocado navio vertical (tam %d) em (%d,%d).\n", ship_size, v_row, v_col);
    } else {
        printf("Falha ao posicionar navio vertical em (%d,%d).\n", v_row, v_col);
    }

    // Exibe o tabuleiro
    printf("\nTabuleiro (0=agua, 3=navio):\n");
    print_board(board);
    printf("\n");
}

// ========================= NÍVEL AVENTUREIRO =========================
void nivel_aventureiro() {
    int board[N][N];
    init_board(board);

    printf("===== NÍVEL AVENTUREIRO =====\n");
    printf("Posicionando 4 navios (2 orthogonais + 2 diagonais)\n");

    int ship_size = 3;

    // Exemplo de coordenadas (todas definidas no código)
    // Navio horizontal 1
    int h1_row = 1, h1_col = 0;
    // Navio vertical 1
    int v1_row = 4, v1_col = 8;
    // Navio diagonal down-right (linha aumenta, coluna aumenta)
    int d1_row = 0, d1_col = 6;  // vai ocupar (0,6),(1,7),(2,8)
    // Navio diagonal down-left (linha aumenta, coluna diminui)
    int d2_row = 6, d2_col = 4;  // vai ocupar (6,4),(7,3),(8,2)

    // Posiciona horizontal
    if (can_place_horizontal(board, h1_row, h1_col, ship_size)) {
        place_horizontal(board, h1_row, h1_col, ship_size);
        printf("Colocado navio horizontal em (%d,%d).\n", h1_row, h1_col);
    } else {
        printf("Falha ao posicionar navio horizontal em (%d,%d).\n", h1_row, h1_col);
    }

    // Posiciona vertical
    if (can_place_vertical(board, v1_row, v1_col, ship_size)) {
        place_vertical(board, v1_row, v1_col, ship_size);
        printf("Colocado navio vertical em (%d,%d).\n", v1_row, v1_col);
    } else {
        printf("Falha ao posicionar navio vertical em (%d,%d).\n", v1_row, v1_col);
    }

    // Posiciona diagonal down-right (dcol = +1)
    if (can_place_diagonal(board, d1_row, d1_col, ship_size, +1)) {
        place_diagonal(board, d1_row, d1_col, ship_size, +1);
        printf("Colocado navio diagonal down-right em (%d,%d).\n", d1_row, d1_col);
    } else {
        printf("Falha ao posicionar navio diagonal down-right em (%d,%d).\n", d1_row, d1_col);
    }

    // Posiciona diagonal down-left (dcol = -1)
    if (can_place_diagonal(board, d2_row, d2_col, ship_size, -1)) {
        place_diagonal(board, d2_row, d2_col, ship_size, -1);
        printf("Colocado navio diagonal down-left em (%d,%d).\n", d2_row, d2_col);
    } else {
        printf("Falha ao posicionar navio diagonal down-left em (%d,%d).\n", d2_row, d2_col);
    }

    // Exibe o tabuleiro
    printf("\nTabuleiro (0=agua, 3=navio):\n");
    print_board(board);
    printf("\n");
}

// ========================= NÍVEL MESTRE =========================

// Gera matriz de habilidade em forma de cone (5x5) com topo em linha 0 do patch:
// Usaremos tamanho 5x5 para exemplificar; 1 indica afetado, 0 não afetado.
void gen_cone(int cone[5][5]) {
    int center = 2; // coluna central em 0..4
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            // largura crescente com a linha (i): row 0 width=1, row1 width=3, row2 width=5, rest full
            int half_width = i; // 0,1,2,3,4 -> but clamp to 2 for 5 width
            int left = center - half_width;
            int right = center + half_width;
            if (left < 0) left = 0;
            if (right > 4) right = 4;
            cone[i][j] = (j >= left && j <= right) ? 1 : 0;
        }
    }
}

// Gera matriz de habilidade em cruz (5x5) com centro em (2,2)
void gen_cross(int cross[5][5]) {
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            cross[i][j] = (i == 2 || j == 2) ? 1 : 0;
}

// Gera matriz de habilidade em "octaedro/losango" (5x5), usando distância Manhattan <=2
void gen_octa(int octa[5][5]) {
    int center = 2;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            int d = abs(i - center) + abs(j - center);
            octa[i][j] = (d <= 2) ? 1 : 0;
        }
    }
}

// Sobrepõe uma matriz de habilidade (m x m) ao tabuleiro, centralizada em (orig_r, orig_c).
// Se uma posição na skill == 1 e o tabuleiro naquela posição == 0, marca com AOE_VAL.
// Não sobrescreve navios (mantemos navios visíveis). Garante limites.
void overlay_skill(int board[N][N], int skill[][5], int m, int orig_r, int orig_c) {
    int center = m / 2;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            if (skill[i][j] != 1) continue;
            int tr = orig_r + (i - center);
            int tc = orig_c + (j - center);
            if (in_bounds(tr, tc)) {
                if (board[tr][tc] == 0) board[tr][tc] = AOE_VAL;
                // se já for navio (3), mantemos 3 para visualização do navio
            }
        }
    }
}

// Exibe uma matriz de habilidade 5x5 no console (útil para debug)
void print_skill(int skill[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", skill[i][j]);
        }
        printf("\n");
    }
}

// Nível Mestre: monta tabuleiro com navios (padrão do aventureiro) e aplica habilidades
void nivel_mestre() {
    int board[N][N];
    init_board(board);

    printf("===== NÍVEL MESTRE =====\n");
    printf("Posicionando navios e aplicando habilidades (cone, cruz, octaedro)\n");

    // Primeiro, posiciona os navios (usando mesma lógica do nível aventureiro)
    int ship_size = 3;
    // Reutilizamos as mesmas coordenadas do nível aventureiro para consistência
    int h1_row = 1, h1_col = 0;
    int v1_row = 4, v1_col = 8;
    int d1_row = 0, d1_col = 6;  // down-right
    int d2_row = 6, d2_col = 4;  // down-left

    if (can_place_horizontal(board, h1_row, h1_col, ship_size)) place_horizontal(board, h1_row, h1_col, ship_size);
    if (can_place_vertical(board, v1_row, v1_col, ship_size)) place_vertical(board, v1_row, v1_col, ship_size);
    if (can_place_diagonal(board, d1_row, d1_col, ship_size, +1)) place_diagonal(board, d1_row, d1_col, ship_size, +1);
    if (can_place_diagonal(board, d2_row, d2_col, ship_size, -1)) place_diagonal(board, d2_row, d2_col, ship_size, -1);

    // Gera as matrizes de habilidade 5x5
    int cone[5][5], cross[5][5], octa[5][5];
    gen_cone(cone);
    gen_cross(cross);
    gen_octa(octa);

    // Exibe as matrizes de habilidade (opcional - para visualização)
    printf("\nMatriz CONE (5x5):\n");
    print_skill(cone);
    printf("\nMatriz CRUZ (5x5):\n");
    print_skill(cross);
    printf("\nMatriz OCTAEDRO (5x5):\n");
    print_skill(octa);

    // Define pontos de origem para cada habilidade no tabuleiro (lin, col)
    // Esses pontos são definidos diretamente no código (exemplos)
    int cone_origin_r = 1, cone_origin_c = 4;   // cone apontando para baixo com topo em (1,4)
    int cross_origin_r = 5, cross_origin_c = 2;  // cruz centrada em (5,2)
    int octa_origin_r = 7, octa_origin_c = 7;   // octaedro com centro em (7,7)

    // Sobrepõe habilidades no tabuleiro (sem sobrescrever navios)
    overlay_skill(board, cone, 5, cone_origin_r, cone_origin_c);
    overlay_skill(board, cross, 5, cross_origin_r, cross_origin_c);
    overlay_skill(board, octa, 5, octa_origin_r, octa_origin_c);

    printf("\nTabuleiro final (0=agua, 3=navio, 5=area de habilidade):\n");
    print_board(board);
    printf("\n");
}

// ========================= MAIN =========================
int main() {
    // Executa cada nível em sequência. Cada nível mostra o estado do tabuleiro
    // conforme os requisitos do respectivo nível. Isso simula a evolução do
    // repositório/solução (você entrega o Novato, depois expande para Aventureiro e Mestre).
    nivel_novato();
    nivel_aventureiro();
    nivel_mestre();

    return 0;
}
