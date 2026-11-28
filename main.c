//Made by 3hoy.
#include <stdio.h>
#include <locale.h>
#include <string.h>

int menu(){
    int opcao;
    char entrada[100];

    setlocale(LC_ALL, "");

    printf("================================\n");
    printf("        Controle de Estoque\n");
    printf("================================\n");
    printf("Selecione uma opção: \n");
    printf("1. Adicionar Item\n");
    printf("2. Remover Item\n");
    printf("3. Listar Estoque\n");
    printf("4. Sair\n");
    printf("Opção: ");

    while(1){
        if(fgets(entrada, sizeof(entrada), stdin) == NULL){
            continue;
        }

        entrada[strcspn(entrada, "\r\n")] = '\0';

        if(strlen(entrada) == 1 && entrada[0] >= '1' && entrada[0] <= '4'){
            opcao = entrada[0] - '0';
            break;
        }
        else{
            printf("Opção inválida! Tente novamente.\n");
            printf("Opção: ");
        }
    }

    return opcao;
}

int main(){

    setlocale(LC_ALL, "");

    FILE *estoque;
    int opcao = menu();

    if(opcao > 0 && opcao < 4){
        while(opcao > 0 && opcao < 4){
            char resposta;

            switch(opcao){

                char nome[50], linha[100];
                int quantidade;

                case 1:
                    estoque = fopen("inventory.txt", "a");

                    printf("Digite o nome do item: ");
                    scanf("%s", nome);
                    printf("Digite a quantidade: ");
                    scanf("%d", &quantidade);

                    if (estoque != NULL){
                        fprintf(estoque, "%s\n", nome);
                        fprintf(estoque, "%d\n", quantidade);
                        fclose(estoque);
                        printf("Item adicionado com sucesso!\n");
                    }

                    break;

                case 2: {
                    FILE *temp = fopen("temp.txt", "w");
                    estoque = fopen("inventory.txt", "r");

                    printf("Digite o nome do item: ");
                    scanf("%s", nome);
                    printf("Digite a quantidade: ");
                    scanf("%d", &quantidade);

                    char linha_qtd[100];
                    int qtd_atual, achou = 0;

                    if(estoque != NULL && temp != NULL){
                        while(fgets(linha, sizeof(linha), estoque) != NULL){
                            linha[strcspn(linha, "\r\n")] = '\0';

                            if(fgets(linha_qtd, sizeof(linha_qtd), estoque) != NULL){
                                linha_qtd[strcspn(linha_qtd, "\r\n")] = '\0';

                                if(strcmp(linha, nome) == 0){
                                    achou = 1;
                                    sscanf(linha_qtd, "%d", &qtd_atual);

                                    if(quantidade < qtd_atual){
                                        fprintf(temp, "%s\n", linha);
                                        fprintf(temp, "%d\n", qtd_atual - quantidade);
                                        printf("Quantidade atualizada com sucesso!\n");
                                    }
                                    else if(quantidade == qtd_atual){
                                        printf("Item removido do estoque!\n");
                                    }
                                    else {
                                        fprintf(temp, "%s\n", linha);
                                        fprintf(temp, "%s\n", linha_qtd);
                                        printf("Estoque insuficiente. Quantidade disponível: %d\n", qtd_atual);
                                    }
                                }
                                else{
                                    fprintf(temp, "%s\n", linha);
                                    fprintf(temp, "%s\n", linha_qtd);
                                }
                            }
                        }

                        if(achou == 0){
                            printf("Item não encontrado.\n");
                        }
                    }

                    if(estoque != NULL) fclose(estoque);
                    if(temp != NULL) fclose(temp);

                    remove("inventory.txt");
                    rename("temp.txt", "inventory.txt");
                    break;
                }

                case 3: {
                    int tem_estoque = 0;
                    char linha_qtd[100];
                    int qtd_item;

                    estoque = fopen("inventory.txt", "r");

                    printf("=============================\n");
                    printf("        Estoque Atual\n");
                    printf("=============================\n");

                    if(estoque != NULL){
                        while(fgets(linha, sizeof(linha), estoque) != NULL){
                            linha[strcspn(linha, "\r\n")] = '\0';

                            if(fgets(linha_qtd, sizeof(linha_qtd), estoque) != NULL){
                                linha_qtd[strcspn(linha_qtd, "\r\n")] = '\0';
                                tem_estoque = 1;
                                sscanf(linha_qtd, "%d", &qtd_item);
                                printf("Nome: %s\n", linha);
                                printf("Quantidade: %d\n\n", qtd_item);
                            }
                        }
                        fclose(estoque);
                    }

                    if(tem_estoque == 0){
                        printf("O estoque está vazio.\n");
                    }

                    break;

                }
            }

            printf("Deseja realizar outra operação? (s/n): ");
            scanf(" %c", &resposta);

            while(1){
                if(resposta == 's' || resposta == 'S'){
                    getchar(); //--> correção de erro. Antes, se você digitava "s" pra fazer outra operação, ele já mostrava a mensagem falando que a sua opção era inválida.
                    opcao = menu();
                    break;
                }
                else if(resposta == 'n' || resposta == 'N'){
                    opcao = 4;
                    break;
                }
                else{
                    printf("Você deve digitar 's' ou 'n'! Tente novamente.\n");
                    scanf(" %c", &resposta);
                }
            }
        }
    }

    if(opcao == 4){
        printf("Obrigado por usar o Controle de Estoques! Até a próxima.\n");
    }

    return 0;
}
