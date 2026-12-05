#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<locale.h>
#include<math.h>
#include<time.h>

//Trabalho realizado por Iuri, Kauãn e Davi

//Definição para a formação de uma função que apague a tela anterior para evitar acumulo indesejado de informações na tela
#ifdef _WIN32
	#define CLEAR "cls"
#else
	#define CLEAR "clear"
#endif

//definição de tamanho para a matriz usada na improssão dos gráficos do jogo
#define T 25

//identificador para cada tipo de função
#define AFIM_CRESCENTE 1
#define AFIM_DECRESCENTE 2
#define QUADRATICA_CIMA 3
#define QUADRATICA_BAIXO 4
#define EXPONENCIAL_CRESCENTE 5
#define EXPONENCIAL_DECRESCENTE 6

//parâmetros de formação das funções matemáticas mostradas nos gráficos
struct funcao{
    int tipo;
    int qtd_pontos;
    float (*pontos)[2]; // ponteiro para arrays de 2 posições (x,y)
    char desc[140];
};

//protótipos de formação do programa
int menu_inicio(); 

void imprimir_regras();

int menu_jogo(struct funcao funcao, int alternativas[4], int menu_jogo);

void limpa_buffer();

void limpa();

void imprime_plano(float (*pontos)[2], int qtd_pontos);

int correcao(int alternativa, int indice_correta);

void imprime_tabela(float (*pontos)[2], int qtd_pontos);

int sortear(int min, int max);

int sortear_alternativas(int tipo_funcao, int alternativas[4]);

void gerar_funcao_afim(struct funcao *funcao);

void gerar_funcao_quadratica(struct funcao *funcao);

void gerar_funcao_exponencial(struct funcao *funcao);

//main, corpo do código
int main(){
    struct funcao funcao = {.tipo = -1, .desc = {0}, .pontos = NULL, .qtd_pontos = 0};

    int op1,op2,score=0, maior_score = 0, alternativas[4], alternativa_correta, num_dicas = 0, funcao_sorteada,cont = 0;

    srand(time(NULL));
    setlocale(LC_ALL, "Portuguese"); //tradução para os textos aceitarem os acentos da lingua portuguesa

    imprimir_regras();

//loop do jogo
    do{
        limpa();
        op1=menu_inicio();

        switch(op1){//o jogo acontece dentro do caso 1 do main dentro de outro loop enquanto o jogador responde as questões
            case 1:
                score = 0;
                cont = 0;

                do{
                    //define o tipo de função matemática que será gerada como a próxima resposta correta a ser impressa para o jogador
                    if(num_dicas == 0){
                        funcao_sorteada = sortear(1, 3);

                        switch(funcao_sorteada){
                            case 1:
                                gerar_funcao_afim(&funcao);
                            break;
                            case 2:
                                gerar_funcao_quadratica(&funcao);
                            break;
                            case 3:
                                gerar_funcao_exponencial(&funcao);
                            break;
                        }

                        alternativa_correta = sortear_alternativas(funcao.tipo, alternativas);
                    }

                    op2 = menu_jogo(funcao, alternativas, num_dicas);

                    //verifica cada resposta do usuário e entrega a pontuação conforme o número de dicas que foram necessárias para a conclução da questão
                    if(op2 != 0){
                        if(correcao(op2, alternativa_correta)){ //retorna um valor verdadeiro ou falso de 0 ou 1 para validar a pontuação certa seguindo a correção
                            score = score + (4 - num_dicas);
                            cont++;
                            num_dicas = 0;

                            if(score > maior_score){
                                maior_score = score;
                            }
                        }else{
                            num_dicas++;
                        }
                    }

                    if(op2 == 0){
                        if(cont !=  0){
                            if(score / cont == 4){
                                printf("\n\tIncrível! Você obteve a pontuação máxima de %d pontos, em uma sequência de %d questões!\n",score,cont);
                            }

                            if(score / cont != 4 && score / cont >= 3){
                                printf("\n\tMuito bem! Você obteve uma pontuação de %d pontos, em uma sequência de %d questões.\n",score,cont);
                            }

                            if(score / cont < 3){
                                printf("\n\tEsta no caminho certo, não desista! Você obteve uma pontuação de %d pontos, em uma sequência de %d questões.\n",score,cont);
                            }
                        }
                        if(cont == 0){
                            printf("\nSequência encerrada sem tentativas.\n");
                        }
                        printf("\n\tPressione ENTER para continuar.\n");

                        getchar();
                    }
                }while(op2!=0);
            break;
            case 2: //impressão da maior pontuação e a última pontuação feita durande o jogo
                printf("Ultimo score: %d\nMaior score: %d\n", score, maior_score);
                printf("\n\tPressione ENTER para continuar.\n ");

                getchar();
            break;
            case 3: //impressão das regras do jogo
                imprimir_regras();
            break;
            case 0:
                printf("\nJogo encerrado!\n"); //encerramento completo do programa
            break;
            default:
                printf("\nAlternativa invalida.\n"); //segurança obrigatória para não quebrar o código com comandos indevidos
                printf("\n\tPressione ENTER para continuar.\n ");

                getchar();
        }
	}while(op1!=0);

    return 0;
}

//função para remover informações desnecessárias na tela, fazendo a divisão de telas pelo escape "presse ENTER"
void limpa(){
	system(CLEAR);
}

//função para limpar o buffer dos scanfs, para o devido funcionamento do escape "presse ENTER"
void limpa_buffer(){
	int aux;

	while ((aux = getchar()) != '\n' && aux != EOF);
}

//sorteia um numero aleatório no intervalo [min, max]
int sortear(int min, int max){
    return rand() % (max - min + 1) + min;
}

//menu para iniciar o jogo, ver score, impressão das regras e o encerramento do programa
int menu_inicio(){
    int alternativa;

    printf("\n\n\n");

    printf("\t\tMATHGUESSER\n"); //tela inicial/tela de retorno do usuário ao sair das questões do jogo
    printf("\n1 - INICIAR");
    printf("\n2 - SCORE");
    printf("\n3 - REGRAS");
    printf("\n0 - SAIR");
    printf("\nAlternativa: ");

    scanf("%d",&alternativa);

    limpa_buffer();
    limpa();

    return alternativa; //retorna o valor para o loop do main realizar a operação correta
}

void imprimir_regras(){  //imprime a descrição do jogo e as regras do jogo para o usuário
    printf("\t\tMATHGUESSER\n");
    printf("\tEste jogo é um quiz matemático em que o jogador terá que identificar a qual tipo de função matemática os gráficos apresentados nas questões pertencem;\n");

    printf("\nPressione ENTER para continuar.\n");
    getchar();

    limpa();

    printf("\t\tMATHGUESSER\n"); 
    printf("\tCOMO O JOGO FUNCIONA?\n\tInicialmente, você reberá o gráfico de uma função no plano cartesiano e quatro alternativas, seu objetivo é analisar essa função e dizer qual das alternativas corresponde a seu tipo.\n\tCaso a alternativa escolhida esteja correta, o jogo segue para a próxima rodada, do contrário, você receberá uma dica.\n\n");
    printf("\tTIPOS DE FUNÇÃO\n\tFunção afim (crescente e decrescente)\n\tFunção quadratica (vértice voltado para cima e vértice voltado para baixo)\n\tFunção exponencial (crescente e decrescente)\n\n");
    printf("\tSISTEMA DE DICAS\n\tVocê pode receber até duas dicas por rodada, sendo elas:\n\t 1 - TABELA: uma tabela com os valores de x e y;\n\t 2 - DESCRIÇÃO: um breve texto que descreve o tipo da da função.\n\n");
    printf("\tSISTEMA DE PONTOS\n\tQuanto menos dicas você usa, mais pontos você ganha por acerto.\n\n\tAcerto sem erros: 4 pontos\n\tAcerto com um erro: 3 pontos\n\tAcerto com dois ou mais erros: 2 pontos\n\n");

    printf("Pressione ENTER para continuar.\n");
    getchar();
}

//realiza a correção da resposta enviada pelo usuário no parâmetro alternativa e a alternativa correta no parâmetro indice_correto, imprime o resultado e o retorna como 0 ou 1 para validar a pontuação correta no main
int correcao(int alternativa, int indice_correta){
    int resultado;

    if((alternativa - 1) == indice_correta){
        printf("Correto!\n");

        resultado = 1;
    }else{
        printf("Incorreto!\n");

        resultado = 0;
    }

    printf("\t\tPressione ENTER para continuar.\n ");
    getchar();

    return resultado;
}

//identifica a opção correta e então junta com as demais alternativas que serão sorteadas para aquela questão especifica do jogo
int sortear_alternativas(int tipo_correto, int alternativas[4]){ //parâmetros: o tipo da função que será avaliada e um array com as alternativas
    int indice_correta = sortear(0, 3), i, j = 0, ja_sorteado;

    alternativas[indice_correta] = tipo_correto;

    for(i = 0; i < 4; i++){
        if(i != indice_correta){
            do{
                alternativas[i] = sortear(1, 6);

                ja_sorteado = 0;

                if(alternativas[i]){
                    for(j = 0; j < i; j++){
                        if(alternativas[i] == alternativas[j]){
                            ja_sorteado = 1;
                            j = i;
                        }
                    }
                }
            }while(alternativas[i] == tipo_correto || ja_sorteado);
        }
    }

    return indice_correta;
}

//menu de interação do usuário com o jogo e impressão dos planos cartecianos
int menu_jogo(struct funcao funcao, int alternativas[4], int num_dicas){
    int opcao, i;

    imprime_plano(funcao.pontos, funcao.qtd_pontos);

    if(num_dicas > 0){
        imprime_tabela(funcao.pontos, funcao.qtd_pontos); //primeira dica (tabela de valores)

        if(num_dicas > 1){
            printf("%s\n\n", funcao.desc); //segunda dica (descirção da função)
        }
    }

    for(i = 0; i < 4; i++){
        printf("\n%d - ", i+1); //realiza a impressão das alternativas que o usuário terá para responder

        switch(alternativas[i]){
            case AFIM_CRESCENTE:
                printf("Função afim crescente");
            break;
            case AFIM_DECRESCENTE:
                printf("Função afim decrescente");
            break;
            case QUADRATICA_CIMA:
                printf("Função quadratica com concavidade para cima");
            break;
            case QUADRATICA_BAIXO:
                printf("Função quadratica com concavidade para baixo");
            break;
            case EXPONENCIAL_CRESCENTE:
                printf("Função exponencial crescente");
            break;
            case EXPONENCIAL_DECRESCENTE:
                printf("Função exponencial decrescente");
            break;
        }
    }

    printf("\n");

    printf("\n0 - SAIR");
    printf("\nResposta: ");

	scanf("%d",&opcao);

	limpa_buffer();
    limpa();

	return opcao;
}

// primeira dica que o usuário receberá será uma tabela de valores
void imprime_tabela(float (*pontos)[2], int qtd_pontos){
    int i;

    printf("\t+----------+----------+\n");
    printf("\t|%5s%-5s|%5s%-5s|\n", "X", "", "Y", "");
    printf("\t+----------+----------+\n");

    for(i = 0; i < qtd_pontos; i++){
        printf("\t|%9.4f%-1s|%9.4f%-1s|\n", pontos[i][0], "", pontos[i][1], "");
    }

    printf("\t+----------+----------+\n");
}

/*
 * Todas funções para gerar pontos seguem o seguinte padrão:
 * - Definem um valor para os coeficientes da função
 * - Definem um intervalo para os valores de x
 * - Calculam os valores de y para cada valor de x dentro desse intervalo
 * - Definem a dica textual que será dada aos jogadores
*/

//formato: f(x) = ax + b
void gerar_funcao_afim(struct funcao *funcao){
    int a, b, min, max, i;

    //sorteando valores para os coeficientes a e b
    do{
        a = sortear(-5, 5);
    }while(a == 0); //evitando que 'a' seja igual a zero

    b = sortear(-5, 5);

    //gerando o intervalo de valores para x [-max, max]
    max = sortear(1, 8);
    min = 0 - max;

    funcao->qtd_pontos = max * 2 + 1; // os pontos vão de min até max, passando pelo ponto (0,y)
    funcao->pontos = realloc(funcao->pontos, sizeof(*funcao->pontos) * funcao->qtd_pontos);

    //calculando os valores de y para cada x no intervalo definido anteriormente
    for(i = 0; i < funcao->qtd_pontos; i++){
        funcao->pontos[i][0] = min + i;
        funcao->pontos[i][1] = a*funcao->pontos[i][0] + b;
    }

    //definindo o tipo variante de função matemática e a descrição da função para ajudar o jogador a partir do segundo erro
    if(a > 0){
        funcao->tipo = AFIM_CRESCENTE;
        strcpy(funcao->desc, "É uma função cujo gráfico é uma reta que forma um ângulo agudo em relação ao eixo x positivo");
    }else{
        funcao->tipo = AFIM_DECRESCENTE;
        strcpy(funcao->desc, "É uma função cujo gráfico é uma reta que forma um ângulo obtuso em relação ao eixo x positivo");
    }

}

//formato: f(x) = a(x - r1)(x - r2)
void gerar_funcao_quadratica(struct funcao *funcao){
    int a, r1, r2;
    int min = -5, max = 5, i;

    //sorteando valores para os coeficientes a e b
    do{
        a = sortear(-2, 2);
    }while(a == 0);

    /*
     * A fim de evitar a impressão de funções que possam confundir o jogador,
     * são gerados, aleatoriamente, dois valores para as raízes da função.
    */

    r1 = sortear(-3, 3);

    do{
        r2 = sortear(-3, 3);
    }while((r2 + 1) == r1 || (r2 - 1) == r1); // garantindo um espaço entre os pontos r1 e r2

    funcao->qtd_pontos = max * 2 + 1;
    funcao->pontos = realloc(funcao->pontos, sizeof(*funcao->pontos) * funcao->qtd_pontos);

    for(i = 0; i < funcao->qtd_pontos; i++){
        funcao->pontos[i][0] = min + i;
        funcao->pontos[i][1] = a*(funcao->pontos[i][0] - r1)*(funcao->pontos[i][0] - r2);
    }

    //definindo o tipo variante de função matemática e a descrição da função para ajudar o jogador a partir do segundo erro
    if(a > 0){
        funcao->tipo = QUADRATICA_CIMA;
        strcpy(funcao->desc, "É uma função cujo gráfico forma curvas, chamadas de parábolas, contendo um ponto mínimo");
    }else{
        funcao->tipo = QUADRATICA_BAIXO;
        strcpy(funcao->desc, "É uma função cujo gráfico forma curvas, chamadas de parábolas, contendo um ponto máximo");
    }
}


//formato: f(x) = a^x
void gerar_funcao_exponencial(struct funcao *funcao){
    float a;
    int max, min, i;

    /*
    * evitando que 'a' caia no intervalo [0.7, 1.3],
    * pois esses valores formam gráficos que podem ser confusos para o usuário
    */
    do{
        a = sortear(1, 20);
    }while(a > 6.0 && a < 14.0);

    a = a/10;

    max = 5;
    min = 0 - max;

    funcao->qtd_pontos = max * 2 + 1;
    funcao->pontos = realloc(funcao->pontos, sizeof(*funcao->pontos) * funcao->qtd_pontos);

    for(i = 0; i < funcao->qtd_pontos; i++){
        funcao->pontos[i][0] = min + i;
        funcao->pontos[i][1] = pow(a, funcao->pontos[i][0]);
    }

    //definindo o tipo variante de função matemática e a descrição da função para ajudar o jogador a partir do segundo erro
    if(a < 1.0){
        funcao->tipo = EXPONENCIAL_DECRESCENTE;
        strcpy(funcao->desc,"Uma função cujo gráfico forma uma curva que interecepta o eixo y no ponto (0,1). Quanto maior o valor de x, menor o valor de y");
    }else{
        funcao->tipo = EXPONENCIAL_CRESCENTE;
        strcpy(funcao->desc,"Uma função cujo gráfico forma uma curva que intercepta o eixo y no ponto (0,1). Quanto maior o valor de x, maior o valor de y");
    }

}

//função do plano cartesiano
//recebe como parâmetro um ponteiro de vetor e a quantidade de pontos
void imprime_plano(float (*pontos)[2], int qtd_pontos){
    const int centro = (T-1)/2;
    int linha, coluna, i, x = 0, y = 0, eh_igual_ponto;

    for (linha = 0; linha < T; linha++){
        for (coluna = 0; coluna < T; coluna++){
            x = coluna - centro;       //centralização da matriz tornando o centro dela em (0,0)
            y = centro - linha;

            eh_igual_ponto = 0;     // inicializa variável, neste caso é falso

            for (i = 0; i < qtd_pontos; i++){
                if ((int) pontos[i][0] == x && (int) pontos[i][1] == y){
                    eh_igual_ponto = 1;     // altera o valor para 1
                    i = qtd_pontos;        // encerra o loop, pois o ponto ja foi encontrado
                }
            }

            if (eh_igual_ponto){    // valor é igual a um, entao condicao eh verdadeira
                printf(" * ");   // teste prioridade, caso não for este, testa os outros e assim imprime todo o plano cartesiano
            }else if (linha == centro){
                if(coluna == centro){
                    printf(" + ");
                }else if(coluna == 0){
                    printf("<--");
                }else if(coluna == T-1){
                    printf("-->");
                }else{
                    printf("---");
                }
            }else if(coluna == centro){
                if(linha == 0){
                    printf(" ^ ");
                }else if(linha == T-1){
                    printf(" v ");
                }else{
                    printf(" | ");
                }
            }else{
                printf(" . ");
            }
        }
        printf("\n");
    }
}


