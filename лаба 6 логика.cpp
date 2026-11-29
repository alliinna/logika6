#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define MAXN 10

/*   СТРУКТУРЫ */
struct Graph {
    int n;
    int a[MAXN][MAXN];
};

struct Node {
    int v;
    struct Node* next;
};

struct ListGraph {
    int n; 
    struct Node* head[MAXN];
};

/*   КОПИРОВАНИЕ   */
struct Graph copyGraph(struct Graph* src) {
    struct Graph r;
    r.n = src->n;
    for (int i = 0; i < src->n; i++)
        for (int j = 0; j < src->n; j++)
            r.a[i][j] = src->a[i][j];
    return r;
}

/*   ПЕЧАТЬ   */
void printMatrix(struct Graph* g) {
    printf("    ");
    for (int j = 0; j < g->n; j++) printf("v%-3d", j);
    printf("\n");
    for (int i = 0; i < g->n; i++) {
        printf("v%-3d", i);
        for (int j = 0; j < g->n; j++)
            printf(" %d  ", g->a[i][j]);
        printf("\n");
    }
}

/* Печать матрицы декартова произведения с координатами (i,j) */
void printMatrixCartesian(struct Graph* r, int n2) {
    printf("        ");
    for (int k = 0; k < r->n; k++) {
        int i = k / n2;
        int j = k % n2;
        printf("(%d,%d) ", i, j);
    }
    printf("\n");
    for (int k = 0; k < r->n; k++) {
        int i = k / n2;
        int j = k % n2;
        printf("(%d,%d) ", i, j);
        for (int m = 0; m < r->n; m++)
            printf("  %d   ", r->a[k][m]);
        printf("\n");
    }
}

void printList(struct ListGraph* g) {
    for (int i = 0; i < g->n; i++) {
        printf("v%d: ", i);
        struct Node* p = g->head[i];
        while (p) { printf("%d ", p->v); p = p->next; }
        printf("\n");
    }
}

/*   ГЕНЕРАЦИЯ С ВЕРОЯТНОСТЬЮ   */
struct Graph randomGraph(int n, double p) {
    struct Graph g;
    g.n = n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            g.a[i][j] = 0;

    /* рёбра */
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if ((double)rand() / RAND_MAX < p) { g.a[i][j] = 1; g.a[j][i] = 1; }

    /* петли */
    for (int i = 0; i < n; i++)
        if ((double)rand() / RAND_MAX < p) g.a[i][i] = 1;

    return g;
}

/*   ПРЕОБРАЗОВАНИЯ МАТРИЦА <-> СПИСОК   */
struct ListGraph matrixToList(struct Graph* g) {
    struct ListGraph lg;
    lg.n = g->n;
    for (int i = 0; i < lg.n; i++) lg.head[i] = NULL;
    for (int i = 0; i < g->n; i++)
        for (int j = g->n - 1; j >= 0; j--)
            if (g->a[i][j]) {
                struct Node* p = (struct Node*)malloc(sizeof(struct Node));
                p->v = j;
                p->next = lg.head[i];
                lg.head[i] = p;
            }
    return lg;
}

struct Graph listToMatrix(struct ListGraph* g) {
    struct Graph mg;
    mg.n = g->n;
    for (int i = 0; i < g->n; i++)
        for (int j = 0; j < g->n; j++)
            mg.a[i][j] = 0;
    for (int i = 0; i < g->n; i++)
        for (struct Node* p = g->head[i]; p; p = p->next) {
            mg.a[i][p->v] = 1;
            mg.a[p->v][i] = 1;
        }
    return mg;
}

void freeList(struct ListGraph* g) {
    for (int i = 0; i < g->n; i++) {
        struct Node* p = g->head[i];
        while (p) { struct Node* t = p->next; free(p); p = t; }
        g->head[i] = NULL;
    }
}

/*   УДАЛЕНИЕ ИЗОЛИРОВАННЫХ ВЕРШИН   */
struct Graph removeIsolated(struct Graph* src) {
    struct Graph g = copyGraph(src);
    int keep[MAXN];
    int newN = 0;
    for (int i = 0; i < g.n; i++) {
        int deg = 0;
        for (int j = 0; j < g.n; j++) if (g.a[i][j]) deg++;
        if (deg > 0) keep[i] = newN++; else keep[i] = -1;
    }
    struct Graph r;
    r.n = newN;
    for (int i = 0; i < newN; i++)
        for (int j = 0; j < newN; j++) r.a[i][j] = 0;
    for (int i = 0; i < g.n; i++) {
        if (keep[i] == -1) continue;
        for (int j = 0; j < g.n; j++) {
            if (keep[j] == -1) continue;
            if (g.a[i][j]) r.a[keep[i]][keep[j]] = 1;
        }
    }
    return r;
}

/*   ОТОЖДЕСТВЛЕНИЕ   */
struct Graph identify(struct Graph* src, int u, int v) {
    struct Graph g = copyGraph(src);
    if (u < 0 || v < 0 || u >= g.n || v >= g.n || u == v) {
        printf("Неверные номера вершин!\n");
        return g;
    }
    int n = g.n;
    int map[MAXN];
    for (int i = 0; i < n; i++) map[i] = -1;

    int idx = 0;
    for (int i = 0; i < n; i++)
        if (i != u && i != v) map[i] = idx++;

    struct Graph r;
    r.n = idx + 1;
    for (int i = 0; i < r.n; i++)
        for (int j = 0; j < r.n; j++) r.a[i][j] = 0;

    /* рёбра и петли между оставшимися вершинами */
    for (int i = 0; i < n; i++) {
        if (i == u || i == v) continue;
        for (int j = 0; j < n; j++) {
            if (j == u || j == v) continue;
            if (g.a[i][j]) r.a[map[i]][map[j]] = 1;
        }
    }

    /* рёбра от z к окружению u и v */
    int z = idx;
    for (int i = 0; i < n; i++) {
        if (i == u || i == v) continue;
        if (g.a[u][i] || g.a[v][i]) {
            r.a[z][map[i]] = 1;
            r.a[map[i]][z] = 1;
        }
    }

    /* петля при u или v переходит на z */
    if (g.a[u][u] || g.a[v][v]) r.a[z][z] = 1;

    return r;
}

/*   СТЯГИВАНИЕ   */
struct Graph contract(struct Graph* src, int u, int v) {
    struct Graph g = copyGraph(src);
    if (u < 0 || v < 0 || u >= g.n || v >= g.n) {
        printf("Неверные номера!\n");
        return g;
    }
    if (!g.a[u][v]) {
        printf("Вершины %d и %d не смежны!\n", u, v);
        return g;
    }
    return identify(&g, u, v);
}

/*   РАСЩЕПЛЕНИЕ   */
struct Graph split(struct Graph* src, int u) {
    struct Graph g = copyGraph(src);
    if (u < 0 || u >= g.n) {
        printf("Неверный номер!\n");
        return g;
    }
    if (g.n >= MAXN) {
        printf("Нельзя расщепить: уже %d вершин (максимум %d)!\n", g.n, MAXN);
        return g;
    }

    struct Graph r = g;
    r.n = g.n + 1;
    int u2 = r.n - 1;

    for (int i = 0; i < r.n; i++) {
        r.a[i][u2] = 0;
        r.a[u2][i] = 0;
    }

    int k = 0;
    for (int i = 0; i < g.n; i++) {
        if (!g.a[u][i]) continue;

        if (i == u) {
            if (k % 2 == 0) {
                r.a[u][u] = 0;
                r.a[u2][u2] = 1;
            }
        }
        else {
            if (k % 2 == 0) {
                r.a[u][i] = 0;
                r.a[i][u] = 0;
                r.a[u2][i] = 1;
                r.a[i][u2] = 1;
            }
        }
        k++;
    }

    r.a[u][u2] = 1;
    r.a[u2][u] = 1;
    return r;
}

/*   ОБЪЕДИНЕНИЕ   */
struct Graph unite(struct Graph* src1, struct Graph* src2) {
    struct Graph g1 = copyGraph(src1);
    struct Graph g2 = copyGraph(src2);
    int n = (g1.n > g2.n) ? g1.n : g2.n;
    struct Graph r;
    r.n = n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) r.a[i][j] = 0;

    for (int i = 0; i < g1.n; i++)
        for (int j = 0; j < g1.n; j++)
            if (g1.a[i][j]) r.a[i][j] = 1;
    for (int i = 0; i < g2.n; i++)
        for (int j = 0; j < g2.n; j++)
            if (g2.a[i][j]) r.a[i][j] = 1;

    return r;
}

/*   ПЕРЕСЕЧЕНИЕ   */
struct Graph intersect(struct Graph* src1, struct Graph* src2) {
    struct Graph g1 = copyGraph(src1);
    struct Graph g2 = copyGraph(src2);
    int n = (g1.n < g2.n) ? g1.n : g2.n;
    struct Graph r;
    r.n = n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int a = (i < g1.n && j < g1.n) ? g1.a[i][j] : 0;
            int b = (i < g2.n && j < g2.n) ? g2.a[i][j] : 0;
            r.a[i][j] = a && b;
        }
    return r;
}

/*   КОЛЬЦЕВАЯ СУММА   */
struct Graph ringSum(struct Graph* src1, struct Graph* src2) {
    struct Graph g1 = copyGraph(src1);
    struct Graph g2 = copyGraph(src2);
    int n = (g1.n > g2.n) ? g1.n : g2.n;
    struct Graph r;
    r.n = n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int a = (i < g1.n && j < g1.n) ? g1.a[i][j] : 0;
            int b = (i < g2.n && j < g2.n) ? g2.a[i][j] : 0;
            r.a[i][j] = a ^ b;
        }
    return r;
}

/*   ДЕКАРТОВО ПРОИЗВЕДЕНИЕ   */
struct Graph cartesian(struct Graph* src1, struct Graph* src2) {
    struct Graph g1 = copyGraph(src1);
    struct Graph g2 = copyGraph(src2);
    struct Graph r;
    int n1 = g1.n, n2 = g2.n;

    r.n = n1 * n2;
    for (int i = 0; i < r.n; i++)
        for (int j = 0; j < r.n; j++) r.a[i][j] = 0;

    /* петли */
    for (int i = 0; i < n1; i++)
        for (int j = 0; j < n2; j++)
            if (g1.a[i][i] || g2.a[j][j]) {
                int id = i * n2 + j;
                r.a[id][id] = 1;
            }

    /* рёбра */
    for (int i1 = 0; i1 < n1; i1++)
        for (int j1 = 0; j1 < n2; j1++) {
            int id1 = i1 * n2 + j1;
            for (int i2 = 0; i2 < n1; i2++)
                for (int j2 = 0; j2 < n2; j2++) {
                    int id2 = i2 * n2 + j2;
                    if (id1 >= id2) continue;
                    if ((i1 == i2 && g2.a[j1][j2]) ||
                        (j1 == j2 && g1.a[i1][i2])) {
                        r.a[id1][id2] = 1;
                        r.a[id2][id1] = 1;
                    }
                }
        }
    return r;
}

/*   СПИСКОВЫЕ ВЕРСИИ   */
struct ListGraph identifyList(struct ListGraph* g, int u, int v) {
    struct Graph m = listToMatrix(g);
    struct Graph r = identify(&m, u, v);
    return matrixToList(&r);
}

struct ListGraph contractList(struct ListGraph* g, int u, int v) {
    struct Graph m = listToMatrix(g);
    struct Graph r = contract(&m, u, v);
    return matrixToList(&r);
}

struct ListGraph splitList(struct ListGraph* g, int u) {
    struct Graph m = listToMatrix(g);
    struct Graph r = split(&m, u);
    return matrixToList(&r);
}

/*   ВЫБОР ГРАФА   */
int chooseGraph(int haveG1, int haveG2) {
    int c;
    printf("Выберите граф (1 — G1, 2 — G2): ");
    if (scanf_s("%d", &c) != 1) return 0;
    if (c == 1 && !haveG1) { printf("G1 ещё не создан!\n"); return 0; }
    if (c == 2 && !haveG2) { printf("G2 ещё не создан!\n"); return 0; }
    if (c != 1 && c != 2) { printf("Неверный выбор!\n"); return 0; }
    return c;
}

void printMenu() {
    printf("\n=========== МЕНЮ ===========\n");
    printf(" 1. Сгенерировать G1 и G2 (с вероятностью)\n");
    printf(" 2. Показать списки смежности\n");
    printf(" 3. Отождествление (матрица)\n");
    printf(" 4. Стягивание ребра (матрица)\n");
    printf(" 5. Расщепление вершины (матрица)\n");
    printf(" 6. Отождествление (список)\n");
    printf(" 7. Стягивание ребра (список)\n");
    printf(" 8. Расщепление вершины (список)\n");
    printf(" 9. Объединение\n");
    printf("10. Пересечение\n");
    printf("11. Кольцевая сумма (без изолированных вершин)\n");
    printf("12. Декартово произведение (координаты (i,j))\n");
    printf("13. Удалить изолированные вершины из G1/G2\n");
    printf(" 0. Выход\n");
    printf("============================\n");
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    struct Graph g1, g2;
    int haveG1 = 0, haveG2 = 0;
    int choice;

    do {
        printMenu();
        printf("Выбор: ");
        if (scanf_s("%d", &choice) != 1) return 1;

        if (choice == 1) {
            int n1, n2;
            double p1, p2;
            printf("Вершин в G1 (<= %d): ", MAXN); scanf_s("%d", &n1);
            printf("Вероятность ребра/петли для G1 (0..1): "); scanf_s("%lf", &p1);
            printf("Вершин в G2 (<= %d): ", MAXN); scanf_s("%d", &n2);
            printf("Вероятность ребра/петли для G2 (0..1): "); scanf_s("%lf", &p2);

            if (n1 < 1) n1 = 1; if (n1 > MAXN) n1 = MAXN;
            if (n2 < 1) n2 = 1; if (n2 > MAXN) n2 = MAXN;
            if (p1 < 0) p1 = 0; if (p1 > 1) p1 = 1;
            if (p2 < 0) p2 = 0; if (p2 > 1) p2 = 1;

            g1 = randomGraph(n1, p1);
            g2 = randomGraph(n2, p2);

            printf("\nG1:\n"); printMatrix(&g1);
            printf("\nG2:\n"); printMatrix(&g2);
            haveG1 = 1; haveG2 = 1;
        }
        else if (choice == 2) {
            if (!haveG1 || !haveG2) { printf("Сначала создайте оба графа!\n"); continue; }
            struct ListGraph l1 = matrixToList(&g1);
            struct ListGraph l2 = matrixToList(&g2);
            printf("\nСписок G1:\n"); printList(&l1);
            printf("\nСписок G2:\n"); printList(&l2);
            freeList(&l1); freeList(&l2);
        }
        else if (choice == 3) {
            int which = chooseGraph(haveG1, haveG2);
            if (!which) continue;
            struct Graph* src = (which == 1) ? &g1 : &g2;
            int u, v; printf("Введите u v: "); scanf_s("%d %d", &u, &v);
            struct Graph r = identify(src, u, v);
            printf("\nРезультат (оригинал не изменён):\n"); printMatrix(&r);
        }
        else if (choice == 4) {
            int which = chooseGraph(haveG1, haveG2);
            if (!which) continue;
            struct Graph* src = (which == 1) ? &g1 : &g2;
            int u, v; printf("Введите u v (смежные): "); scanf_s("%d %d", &u, &v);
            struct Graph r = contract(src, u, v);
            printf("\nРезультат:\n"); printMatrix(&r);
        }
        else if (choice == 5) {
            int which = chooseGraph(haveG1, haveG2);
            if (!which) continue;
            struct Graph* src = (which == 1) ? &g1 : &g2;
            int u; printf("Введите u: "); scanf_s("%d", &u);
            struct Graph r = split(src, u);
            printf("\nРезультат:\n"); printMatrix(&r);
        }
        else if (choice == 6) {
            int which = chooseGraph(haveG1, haveG2);
            if (!which) continue;
            struct Graph* src = (which == 1) ? &g1 : &g2;
            int u, v; printf("Введите u v: "); scanf_s("%d %d", &u, &v);
            struct ListGraph l1 = matrixToList(src);
            struct ListGraph r = identifyList(&l1, u, v);
            printf("\nРезультат:\n"); printList(&r);
            freeList(&l1); freeList(&r);
        }
        else if (choice == 7) {
            int which = chooseGraph(haveG1, haveG2);
            if (!which) continue;
            struct Graph* src = (which == 1) ? &g1 : &g2;
            int u, v; printf("Введите u v (смежные): "); scanf_s("%d %d", &u, &v);
            struct ListGraph l1 = matrixToList(src);
            struct ListGraph r = contractList(&l1, u, v);
            printf("\nРезультат:\n"); printList(&r);
            freeList(&l1); freeList(&r);
        }
        else if (choice == 8) {
            int which = chooseGraph(haveG1, haveG2);
            if (!which) continue;
            struct Graph* src = (which == 1) ? &g1 : &g2;
            int u; printf("Введите u: "); scanf_s("%d", &u);
            struct ListGraph l1 = matrixToList(src);
            struct ListGraph r = splitList(&l1, u);
            printf("\nРезультат:\n"); printList(&r);
            freeList(&l1); freeList(&r);
        }
        else if (choice == 9) {
            if (!haveG1 || !haveG2) { printf("Сначала создайте оба графа!\n"); continue; }
            struct Graph r = unite(&g1, &g2);
            printf("\nG1 U G2:\n"); printMatrix(&r);
        }
        else if (choice == 10) {
            if (!haveG1 || !haveG2) { printf("Сначала создайте оба графа!\n"); continue; }
            struct Graph r = intersect(&g1, &g2);
            printf("\nG1 >< G2:\n"); printMatrix(&r);
        }
        else if (choice == 11) {
            if (!haveG1 || !haveG2) { printf("Сначала создайте оба графа!\n"); continue; }
            struct Graph r = ringSum(&g1, &g2);
            struct Graph r2 = removeIsolated(&r);
            printf("\nG1 + G2 (без изолированных вершин):\n");
            printMatrix(&r2);
        }
        else if (choice == 12) {
            if (!haveG1 || !haveG2) { printf("Сначала создайте оба графа!\n"); continue; }
            struct Graph r = cartesian(&g1, &g2);
            if (r.n > 0) {
                printf("\nG1 x G2 (координаты (i,j)):\n");
                printMatrixCartesian(&r, g2.n);
            }
        }
        else if (choice == 13) {
            int which = chooseGraph(haveG1, haveG2);
            if (!which) continue;
            if (which == 1) g1 = removeIsolated(&g1);
            else            g2 = removeIsolated(&g2);
            printf("\nГотово. Новый граф:\n");
            printMatrix(which == 1 ? &g1 : &g2);
        }
        else if (choice == 0) {
            printf("Пока!\n");
        }
        else {
            printf("Нет такого пункта\n");
        }
    } while (choice != 0);

    return 0;
}