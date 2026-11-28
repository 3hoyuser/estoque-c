//Made by 3hoy.
#include <stdio.h>
#include <locale.h>
#include <string.h>

int menu(){
    int opcao;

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
    scanf("%d", &opcao);

    while(1){
        if(opcao < 1 || opcao > 4){
            printf("Opção inválida! Tente novamente.\n");
            printf("Opção: ");
            scanf("%d", &opcao);
        }
        else if(opcao >= 1 && opcao <= 4){
            break;
        }
    }

    return opcao;
}

int main(){

    setlocale(LC_ALL, "");

    FILE *estoque;
    int opcao = menu();

    if(opcao == 4)
        printf("Obrigado por usar o Controle de Estoques! Até a próxima.");

    else{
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
                    printf("Item adicionado com sucesso!\n");

                    /* muito ineficiente e complicado. --> servia pra concatenar as duas strings e imprimir uma coisa só no arquivo, mas usar dois fprintf's é mais fácil kkkkkk
                    strcat(nome, "\n");
                    strcat(nome, quantidade);
                    */

                    fprintf(estoque, "Nome: %s\n", nome);
                    fprintf(estoque, "Quantidade: %d\n", quantidade);

                    fclose(estoque);
                    break;

                case 2:
                    FILE *temp = fopen("temp.txt", "w");
                    estoque = fopen("inventory.txt", "r");

                    printf("Digite o nome do item: ");
                    scanf("%s", nome);
                    printf("Digite a quantidade: ");
                    scanf("%d", &quantidade);

                    char esperado[100], linha_qtd[300];
                    int qtd_atual, achou = 0;
                    sprintf(esperado, "Nome: %s", nome); //--> monta a linha da maneira certa para ser comparada.

                    while(fgets(linha, sizeof(linha), estoque) != NULL){
                        linha[strcspn(linha, "\n")] = '\0';

                        if(fgets(linha_qtd, sizeof(linha_qtd), estoque) != NULL){
                            linha_qtd[strcspn(linha_qtd, "\n")] = '\0';

                            if(strcmp(linha, esperado) == 0){
                                achou = 1;
                                sscanf(linha_qtd, "Quantidade: %d", &qtd_atual);

                                if(quantidade < qtd_atual){
                                    fprintf(temp, "%s\n", linha);
                                    fprintf(temp, "Quantidade: %d\n", qtd_atual - quantidade);
                                    printf("Quantidade atualizada com sucesso!\n");
                                }
                                else if(quantidade == qtd_atual){
                                    printf("Item removido do estoque!\n");
                                }
                                else{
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

                    fclose(estoque);
                    fclose(temp);

                    remove("inventory.txt");
                    rename("temp.txt", "inventory.txt");
                    break;
                
                case 3:
                    int tem_estoque = 0;

                    estoque = fopen("inventory.txt", "r");

                    printf("=============================\n");
                    printf("        Estoque Atual\n");
                    printf("=============================\n");

                    while(fgets(linha, sizeof(linha), estoque) != NULL){
                        tem_estoque = 1;
                        printf("%s", linha);
                    }

                    if(tem_estoque == 0){
                        printf("O estoque está vazio.\n");
                    }

                    fclose(estoque);

                    break;
            }

            printf("Deseja realizar outra operação? (s/n): ");
            scanf(" %c", &resposta);

            while(1){
                if(resposta == 's' || resposta == 'S'){
                    opcao = menu();
                    break;
                }
                else if(resposta == 'n' || resposta == 'N'){
                    printf("Obrigado por usar o Controle de Estoques! Até a próxima.");
                    opcao = 4;
                    break;
                }
                else{
                    printf("Você deve digitar 's' ou 'n'! Tente novamente.");
                    scanf(" %c", &resposta);
                }
                
            }
        }
    }
        
    return 0;
}