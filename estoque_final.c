#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

const int MAX = 50;
int ordenado = 0;

typedef struct TProduto {
    long int codigo;
    int grupo;
    char descricao[41];
    char unidade[3];
    float quantidade;
    float pr_fab;
    float pr_venda;
    int lucro_min;
    float estoque_min;
} Tproduto;

void leitura(Tproduto estoque[], int *tamanho);
void gravacao(Tproduto estoque[], int tamanho);
int pesquisabinaria(Tproduto estoque[], char chave[], int tamanho);
int vazio(int tamanho);
void ordena(Tproduto estoque[], int tamanho);
void inclusao(Tproduto estoque[], int *tamanho);
void alteracao(Tproduto estoque[], int tamanho);
void excluir(Tproduto estoque[], int *tamanho);
void relatorio_geral(Tproduto estoque[], int tamanho);
void relatorio_precos(Tproduto estoque[], int tamanho);
void estoque_abaixo_minimo(Tproduto estoque[], int tamanho);
void venda_produto(Tproduto estoque[], int tamanho);
void busca_por_descricao(Tproduto estoque[], int tamanho);
void busca_por_codigo(Tproduto estoque[], int tamanho);

int main() {
    setlocale(LC_ALL, "Portuguese");

    Tproduto estoque[MAX];
    int tamanho = 0, opcao;
    leitura(estoque, &tamanho);

    do {
        printf("\n========== MENU PRINCIPAL ==========\n");
        printf("1. Inclusão de Produto\n");
        printf("2. Alteração de Produto\n");
        printf("3. Exclusão de Produto\n");
        printf("4. Relatório de Produtos\n");
        printf("5. Relatório de Preços\n");
        printf("6. Busca por Código\n");
        printf("7. Pesquisa por Descrição\n");
        printf("8. Produtos com Estoque Abaixo do Mínimo\n");
        printf("9. Venda de Produtos\n");
        printf("0. Sair\n");
        printf("====================================\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        fflush(stdin);
        system("cls");

        switch (opcao) {

            case 1:
                inclusao(estoque, &tamanho);
                gravacao(estoque, tamanho);
                break;

            case 2:
                alteracao(estoque, tamanho);
                gravacao(estoque, tamanho);
                break;

            case 3:
                excluir(estoque, &tamanho);
                gravacao(estoque, tamanho);
                break;

            case 4:
                relatorio_geral(estoque, tamanho);
                break;

            case 5:
                relatorio_precos(estoque, tamanho);
                break;

            case 6:
                busca_por_codigo(estoque, tamanho);
                break;

            case 7:
                busca_por_descricao(estoque, tamanho);
                break;

            case 8:
                estoque_abaixo_minimo(estoque, tamanho);
                break;

            case 9:
                venda_produto(estoque, tamanho);
                gravacao(estoque, tamanho);
                break;

            case 0:
                printf("Obrigado por usar nosso sistema!\n");
                exit(0);

            default:
                printf("Opção inválida!\n");
        }
    } while (opcao != 0);
}

void leitura(Tproduto estoque[], int *tamanho) {
    FILE *arquivo = fopen("estoque.dat", "a+b");
    if (!arquivo) {
        printf("Erro ao abrir arquivo!");
        return;
    }
    while (fread(&estoque[*tamanho], sizeof(Tproduto), 1, arquivo))
        (*tamanho)++;
    fclose(arquivo);
}

void gravacao(Tproduto estoque[], int tamanho) {
    FILE *arquivo = fopen("estoque.dat", "w+b");
    if (!arquivo) {
        printf("Erro ao abrir arquivo!");
        return;
    }
    for (int i = 0; i < tamanho; i++)
        fwrite(&estoque[i], sizeof(Tproduto), 1, arquivo);
    fclose(arquivo);
}

int pesquisabinaria(Tproduto estoque[], char chave[], int tamanho) {
    if (vazio(tamanho)) return -1;

    if (!ordenado) {
        ordena(estoque, tamanho);
        ordenado = 1;
    }

    long int busca = atol(chave);

    int inicio = 0, fim = tamanho - 1;
    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;

        if (estoque[meio].codigo == busca)
            return meio;

        if (estoque[meio].codigo < busca)
            inicio = meio + 1;
        else
            fim = meio - 1;
    }
    return -1;
}

int vazio(int tamanho) {
    if (tamanho == 0) {
        printf("\nNenhum registro encontrado!\n");
        return 1;
    }
    return 0;
}

void ordena(Tproduto estoque[], int tamanho) {
    Tproduto aux;
    for (int i = 0; i < tamanho - 1; i++)
        for (int j = i + 1; j < tamanho; j++)
            if (estoque[i].codigo > estoque[j].codigo) {
                aux = estoque[i];
                estoque[i] = estoque[j];
                estoque[j] = aux;
            }
}

void inclusao(Tproduto estoque[], int *tamanho) {
    if (*tamanho == MAX) {
        printf("Erro: Limite máximo atingido.\n");
        return;
    }

    Tproduto p;

    printf("Código: ");
    scanf("%ld", &p.codigo);

    if (p.codigo <= 0) {
        printf("Erro: Código deve ser um valor positivo!\n");
        return;
    }

    char chave[20];
    sprintf(chave, "%ld", p.codigo);

    if (pesquisabinaria(estoque, chave, *tamanho) >= 0) {
        printf("Código já cadastrado!\n");
        return;
    }

    printf("Grupo:\n1)bolo\n2)cones\n3)pães\nInsira: ");
    scanf("%d", &p.grupo);
    fflush(stdin);

    printf("Descrição: ");
    fgets(p.descricao, 41, stdin);
    p.descricao[strcspn(p.descricao, "\n")] = '\0';

    printf("Unidade (KG, UN...): ");
    scanf("%s", p.unidade);

    printf("Quantidade: ");
    scanf("%f", &p.quantidade);
    if (p.quantidade < 0) {
        printf("Erro: Quantidade não pode ser negativa!\n");
        return;
    }

    printf("Preço de fabricação: ");
    scanf("%f", &p.pr_fab);
    if (p.pr_fab < 0) {
        printf("Erro: Preço de fabricação não pode ser negativo!\n");
        return;
    }

    printf("Preço de venda: ");
    scanf("%f", &p.pr_venda);
    if (p.pr_venda < 0) {
        printf("Erro: Preço de venda não pode ser negativo!\n");
        return;
    }

    printf("Lucro mínimo (%%): ");
    scanf("%d", &p.lucro_min);
    if (p.lucro_min < 0) {
        printf("Erro: Lucro mínimo não pode ser negativo!\n");
        return;
    }

    printf("Estoque mínimo: ");
    scanf("%f", &p.estoque_min);
    if (p.estoque_min < 0) {
        printf("Erro: Estoque mínimo não pode ser negativo!\n");
        return;
    }

    estoque[*tamanho] = p;
    (*tamanho)++;

    ordenado = 0;

    printf("\nProduto cadastrado com sucesso!\n");
    system("pause");
    system("cls");
}

void alteracao(Tproduto estoque[], int tamanho) {
    long int codigo;
    printf("Digite o código do produto a alterar: ");
    scanf("%ld", &codigo);

    char chave[20];
    sprintf(chave, "%ld", codigo);

    int pos = pesquisabinaria(estoque, chave, tamanho);
    if (pos < 0) {
        printf("Produto não encontrado!\n");
        return;
    }

    int opcao;

    do {
        printf("\n=== ALTERAR PRODUTO ===\n");
        printf("Código: %ld\n", estoque[pos].codigo);
        printf("1 - Grupo (atual: %d)\n", estoque[pos].grupo);
        printf("2 - Descrição (atual: %s)\n", estoque[pos].descricao);
        printf("3 - Unidade (atual: %s)\n", estoque[pos].unidade);
        printf("4 - Quantidade (atual: %.2f)\n", estoque[pos].quantidade);
        printf("5 - Preço de fabricação (atual: %.2f)\n", estoque[pos].pr_fab);
        printf("6 - Preço de venda (atual: %.2f)\n", estoque[pos].pr_venda);
        printf("7 - Lucro mínimo %% (atual: %d)\n", estoque[pos].lucro_min);
        printf("8 - Estoque mínimo (atual: %.2f)\n", estoque[pos].estoque_min);
        printf("0 - Voltar\n");
        printf("Escolha o que deseja alterar: ");
        scanf("%d", &opcao);
        fflush(stdin);

        switch (opcao) {
            case 1:
                printf("Novo grupo:\n1)bolo\n2)cones\n3)pães\nInsira: ");
                scanf("%d", &estoque[pos].grupo);
                break;

            case 2:
                printf("Nova descrição: ");
                fflush(stdin);
                fgets(estoque[pos].descricao, 41, stdin);
                estoque[pos].descricao[strcspn(estoque[pos].descricao, "\n")] = '\0';
                break;

            case 3:
                printf("Nova unidade: ");
                scanf("%s", estoque[pos].unidade);
                break;

            case 4: {
                float nova_qtd;
                printf("Nova quantidade: ");
                scanf("%f", &nova_qtd);
                if (nova_qtd < 0) {
                    printf("Erro: Quantidade não pode ser negativa! Valor não alterado.\n");
                } else {
                    estoque[pos].quantidade = nova_qtd;
                }
                break;
            }

            case 5: {
                float novo_fab;
                printf("Novo preço de fabricação: ");
                scanf("%f", &novo_fab);
                if (novo_fab < 0) {
                    printf("Erro: Preço de fabricação não pode ser negativo! Valor não alterado.\n");
                } else {
                    estoque[pos].pr_fab = novo_fab;
                }
                break;
            }

            case 6: {
                float novo_venda;
                printf("Novo preço de venda: ");
                scanf("%f", &novo_venda);
                if (novo_venda < 0) {
                    printf("Erro: Preço de venda não pode ser negativo! Valor não alterado.\n");
                } else {
                    estoque[pos].pr_venda = novo_venda;
                }
                break;
            }

            case 7: {
                int novo_lucro;
                printf("Novo lucro mínimo (%%): ");
                scanf("%d", &novo_lucro);
                if (novo_lucro < 0) {
                    printf("Erro: Lucro mínimo não pode ser negativo! Valor não alterado.\n");
                } else {
                    estoque[pos].lucro_min = novo_lucro;
                }
                break;
            }

            case 8: {
                float novo_estmin;
                printf("Novo estoque mínimo: ");
                scanf("%f", &novo_estmin);
                if (novo_estmin < 0) {
                    printf("Erro: Estoque mínimo não pode ser negativo! Valor não alterado.\n");
                } else {
                    estoque[pos].estoque_min = novo_estmin;
                }
                break;
            }

            case 0:
                printf("Voltando ao menu...\n");
                break;

            default:
                printf("Opção inválida!\n");
        }

        if (opcao != 0 && opcao >= 1 && opcao <= 8)
            printf("Operação concluída!\n");

    } while (opcao != 0);

    system("pause");
    system("cls");
}

void excluir(Tproduto estoque[], int *tamanho) {
    char codigo[20];
    printf("Digite o código a excluir: ");
    scanf("%s", codigo);

    int pos = pesquisabinaria(estoque, codigo, *tamanho);
    if (pos < 0) {
        printf("Produto não encontrado!\n");
        return;
    }

    for (int i = pos; i < *tamanho - 1; i++)
        estoque[i] = estoque[i + 1];

    (*tamanho)--;

    printf("Produto excluído com sucesso!\n");
    system("pause");
    system("cls");
}

void relatorio_geral(Tproduto estoque[], int tamanho) {
    if (tamanho == 0) {
        printf("\nNenhum registro encontrado!\n");
        system("pause");
        system("cls");
        return;
    }

    ordena(estoque, tamanho);

    int i = 0;
    while (i < tamanho) {

        printf("CODIGO  DESCRICAO                 QTD   EST.MIN\n");
        printf("---------------------------------------------------\n");

        for (int j = 0; j < 2 && i < tamanho; j++, i++) {
            printf("%ld   %-20s          %.2f   %.2f\n",
                   estoque[i].codigo, estoque[i].descricao,
                   estoque[i].quantidade, estoque[i].estoque_min);
        }

        printf("---------------------------------------------------\n");

        if (i < tamanho) {
            printf("Pressione qualquer tecla para ver os próximos produtos...\n");
            system("pause");
            system("cls");
        }
    }

    printf("Fim do relatório.\n");
    system("pause");
    system("cls");
}

void relatorio_precos(Tproduto estoque[], int tamanho) {
    if (tamanho == 0) {
        printf("\nNenhum registro encontrado!\n");
        system("pause");
        system("cls");
        return;
    }

    ordena(estoque, tamanho);

    int i = 0;
    while (i < tamanho) {

        printf("CODIGO      DESCRICAO                                   PREÇO FAB   PREÇO VENDA   LUCRO\n");
        printf("----------------------------------------------------------------------------------------------------\n");

        for (int j = 0; j < 15 && i < tamanho; j++, i++) {

            float lucro = estoque[i].pr_venda - estoque[i].pr_fab;

            printf("%-10ld  %-40s  %10.2f   %10.2f   %10.2f\n",
                   estoque[i].codigo,
                   estoque[i].descricao,
                   estoque[i].pr_fab,
                   estoque[i].pr_venda,
                   lucro);
        }

        printf("----------------------------------------------------------------------------------------------------\n");

        if (i < tamanho) {
            printf("Pressione qualquer tecla para ver os próximos produtos...\n");
            system("pause");
            system("cls");
        }
    }

    printf("Fim do relatório.\n");
    system("pause");
    system("cls");
}

void estoque_abaixo_minimo(Tproduto estoque[], int tamanho) {
    printf("PRODUTOS COM ESTOQUE ABAIXO DO MINIMO\n");
    printf("CODIGO     DESCRICAO            QTD     EST.MIN\n");
    printf("------------------------------------------------\n");

    int ok = 0;

    for (int i = 0; i < tamanho; i++) {
        if (estoque[i].quantidade < estoque[i].estoque_min) {
            printf("%ld      %-20s      %.2f   %.2f\n",
                   estoque[i].codigo,
                   estoque[i].descricao,
                   estoque[i].quantidade,
                   estoque[i].estoque_min);
            ok = 1;
        }
    }

    if (!ok)
        printf("Nenhum produto abaixo do mínimo!\n");

    printf("------------------------------------------------\n");
    system("pause");
    system("cls");
}

void venda_produto(Tproduto estoque[], int tamanho) {
    long int codigo;
    int qtd;

    if (vazio(tamanho)) return;

    printf("Código do produto vendido: ");
    scanf("%ld", &codigo);

    char chave[20];
    sprintf(chave, "%ld", codigo);

    int pos = pesquisabinaria(estoque, chave, tamanho);

    if (pos < 0) {
        printf("Produto não encontrado!\n");
        system("pause");
        system("cls");
        return;
    }

    printf("Quantidade vendida: ");
    scanf("%d", &qtd);

    if (qtd <= 0) {
        printf("Erro: Quantidade vendida deve ser maior que zero!\n");
        system("pause");
        system("cls");
        return;
    }

    if (qtd > estoque[pos].quantidade) {
        printf("Estoque insuficiente! Estoque atual: %.2f\n", estoque[pos].quantidade);
        system("pause");
        system("cls");
        return;
    }

    estoque[pos].quantidade -= qtd;

    printf("Venda registrada com sucesso!\n");
    printf("Novo estoque: %.2f\n", estoque[pos].quantidade);
    system("pause");
    system("cls");
}

void busca_por_descricao(Tproduto estoque[], int tamanho) {
    if (vazio(tamanho)) return;

    char chave[41];

    printf("Digite o início da descrição para buscar: ");
    fflush(stdin);
    fgets(chave, 41, stdin);
    chave[strcspn(chave, "\n")] = '\0';

    printf("\nRESULTADOS DA BUSCA POR: \"%s\"\n", chave);
    printf("CODIGO     DESCRICAO            QTD\n");
    printf("-------------------------------------------\n");

    int encontrados = 0;

    for (int i = 0; i < tamanho; i++) {
        if (strncasecmp(estoque[i].descricao, chave, strlen(chave)) == 0) {
            printf("%ld   %-20s  %.2f\n",
                   estoque[i].codigo,
                   estoque[i].descricao,
                   estoque[i].quantidade);
            encontrados = 1;
        }
    }

    if (!encontrados)
        printf("Nenhum produto encontrado!\n");

    printf("-------------------------------------------\n");
    system("pause");
    system("cls");
}

void busca_por_codigo(Tproduto estoque[], int tamanho) {
    long int chave;

    if (vazio(tamanho)) return;

    printf("Digite o código exato para buscar: ");
    scanf("%ld", &chave);

    char texto[20];
    sprintf(texto, "%ld", chave);

    int pos = pesquisabinaria(estoque, texto, tamanho);

    if (pos < 0) {
        printf("\nProduto não encontrado!\n");
    } else {
        printf("\n=== PRODUTO ENCONTRADO ===\n");
        printf("Código: %ld\n", estoque[pos].codigo);
        printf("Descrição: %s\n", estoque[pos].descricao);
        printf("Unidade: %s\n", estoque[pos].unidade);
        printf("Quantidade: %.2f\n", estoque[pos].quantidade);
        printf("Preço fábrica: %.2f\n", estoque[pos].pr_fab);
        printf("Preço venda: %.2f\n", estoque[pos].pr_venda);
        printf("Lucro mínimo: %d\n", estoque[pos].lucro_min);
        printf("Estoque mínimo: %.2f\n", estoque[pos].estoque_min);
        printf("===========================\n");
    }

    system("pause");
    system("cls");
}




