/*
Todos os algoritmos que eu fiz de arvorer geradora minima e caminho minimo presupoen que a arv
*/

#include <cstdio>
#include <cstring>
#include <ctime>
#include <algorithm>
#include <climits>
#define TamInit 200000
#define TamStr 400

struct Vertice;
struct Vizinho;


struct Vertice{
    int dado;
    int grau = 0;
    int qtVizinhos = 0;
    bool pintado = false;
    Vizinho *comecoVizinho = NULL;
    Vizinho *finalVizinho = NULL;

};
struct Vizinho
{
    int peso;
    bool pintado = false;
    Vertice *pai;
    Vertice *vizinho = NULL;
    Vizinho *prox = NULL;
};

struct Grafo{
    Vertice **ListaVertices = NULL;
    bool direcionado = false;
    int grauRegular = -1;
    int qtVertices = 0;
    int maxVertices;
};

struct DadosGrafo
{
    int qtVertices;
    int grauRegular = -1;
    bool direcionado;
    int preenchimentoArestas;
};

//DECLARAÇÕES DE FUNÇÕES
void menu();
void liberaVertices(Grafo *g , int tamanho);
void inicializaGrafo(Grafo **gr , int tamanho);
void LiberaGrafo(Grafo **g);
int intRand(int num);
void printGrafo(Grafo *g);
void preencherGrafo(Grafo *g , DadosGrafo *dg);
DadosGrafo* getDadosGrafo();
void conectandoVertices(Grafo *g);
void conectar(Grafo *g, int v1 , int v2 , int peso);
void conectar(Grafo *g, char v1 , char v2 , int peso);
bool inserirVertice(Grafo *g , int c);
void lerArquivoDOT(Grafo **g);
void geraArquivoDOT(Grafo *g);
Vizinho* temVizinho(Vertice *v, Vertice *buscado);
bool conectarUM(Grafo *g, int v1 , int v2 , int peso);
bool temVertice(Grafo *g, int dado);
void inserirConectar(Grafo *g , int v1 , int v2 , int peso);
void algoritmoPrim(Grafo **gr , int ind);
void algoritmoKruskal(Grafo **gr);
int algoritoDijkstra( Grafo *g, int **disntanciaMinima);
bool pintarCaminho(Grafo*g, int *caminho , int qtCaminhos);

//FUNÇÕES AUXILIARES
void cleanBuffer(){
    /*
    Verifica se tem alguam coisa no baffer se não tiver o usuario e obrigado a aperta enter para sair do clean buffer, validos para quando o programador usa o scanf
    */
    char c;
    while ((c = getchar()) != '\n' && c !=  EOF);
}
void cleanBuffer(char *s , int max){
    /*
    cleanBuffer modificado com a sobrecarga para especificamente strings, se string esta no seu tamanho maximo ele verifica o buffer e limpa mais se ela tiver no limite o usario teria que aperta enter para sair
    */
    int tam =strlen(s) - 1;// ultimo indice
    if (s[tam] == '\n') s[tam] = '\0';// se ela tiver não tiver cheia e tiver um '\n' no meio da string ele substitui pelo '\0
    else if (tam == max) cleanBuffer();// se passo ou esta no maximo ela limpa o buffer
}
bool letInt(int &n){
    /*
    Verifica se o int e valida ou não
    */
    if (scanf("%d" , &n) != 1)// se o scanf não retorna corretamente ele limpa o '\n' e retorn false
    {
        cleanBuffer();
        return false;
    }
    //Se não limpa o buffer e retorna true 
    cleanBuffer();
    return true;
}

//DECLARAÇÃO DO MAIN
int main()
{
    srand(time(NULL));// base do valor aleatorio
    menu();
    return 0;
}

//FUNÇÕES DO CÓDIGO
void menu(){
    int op;
    Grafo *grafo = NULL;
    int *caminhoInds = NULL;
    int qtIndsCaminhos = 0;
    inicializaGrafo(&grafo , TamInit);
    do
    {
        for ( int i = 0; i < 30; i++)printf("\n");

        printf("\n=== MENU ===\n");

        printf("\n1-> Renicializar grafo");
        printf("\n2-> Gerar grafo");
        printf("\n3-> Conectar vertices");
        printf("\n4-> Gera Arquivo .DOT");
        printf("\n5-> Ler o Arquivo .DOT");
        printf("\n6-> Mostra tabela do grafo");
        printf("\n7-> Gera PRIM");
        printf("\n8-> Gera KRUSKAL");
        printf("\n9-> Encontrar Caminho Minimo");
        printf("\n0-> sair");
        printf("\nEscolhe: ");
        if (!letInt(op)) op = -1;
        switch (op)
        {
        case 1:
            inicializaGrafo(&grafo, TamInit);
            break;
        case 2:
            preencherGrafo(grafo , getDadosGrafo());
            break;
        case 3:
            conectandoVertices(grafo);
            break;
        case 4:
            geraArquivoDOT(grafo);
            break;
        case 5:
            lerArquivoDOT(&grafo);
            break;
        case 6:
            printGrafo(grafo);
            break;
        case 7:
            algoritmoPrim(&grafo, intRand(grafo->qtVertices-1));
            break;
        case 8:
            algoritmoKruskal(&grafo);
            break;
        case 9:
            if(caminhoInds != NULL) delete []caminhoInds;
            qtIndsCaminhos = algoritoDijkstra(grafo, &caminhoInds);
            pintarCaminho(grafo, caminhoInds,qtIndsCaminhos);
            printf("\n%d" , qtIndsCaminhos);
            break;
        case 0:
            break;
        default:
            break;
        }
         printf("\n\n\n Precione qualquer teclar para seguir");
        system("pause");
    } while (op != 0);
    LiberaGrafo(&grafo);
    if(caminhoInds != NULL) delete []caminhoInds;
}

void liberaVertices(Grafo *g , int tamanho){// libera os vizinhos e os vertices da lista encadeada de vertices
    Vizinho *del, *atual;
    for(int i  = 0; i < g->maxVertices;i++)
    {
        if(g->ListaVertices[i] != NULL)
        {
            atual = g->ListaVertices[i]->comecoVizinho;
            while (atual != NULL)
            {
                del = atual;
                atual = atual->prox;
                delete del;
            }
            delete g->ListaVertices[i];
            g->ListaVertices[i] = NULL;
        }
    }
    g->qtVertices = 0;

}

void inicializaGrafo(Grafo **gr , int tamanho){
    /*
    Reinializa o grafo caso 
    */
    if (*gr == NULL)
    {
        Grafo *temp;// chama um variavel auxilia para facilitar a escrita sem precisar ficar escrevendo (*gr)
        *gr = new Grafo;// instancia a ponteiro para granfo *gr com new Grafo
        temp = *gr;
        temp->ListaVertices = new Vertice*[tamanho];// // instancia a ponteiro para a lista de ponteiros para vertices
        for(int i = 0; i < tamanho;i++) temp->ListaVertices[i] = NULL;// incializa todos como nulo
        temp->maxVertices = tamanho;
        temp->qtVertices = 0;
    }
    else
    {
        liberaVertices(*gr , tamanho);
    }
}

void LiberaGrafo(Grafo **g){
    /*
    libera o grafo todo
    */
    if(*g ==  NULL) return; 
    liberaVertices(*g , (*g)->maxVertices);
    delete [](*g)->ListaVertices;// libera a lista de vestices
    delete *g; // delete o grafo
    *g =  NULL; 
}
 
int intRand(int num){
    /*
    returna um aleatoria entre 0 e num(desconsiderando num)
    */
    return (rand() % num);
}

void printGrafo(Grafo *g){
    /*
    printa o granfo
    */
    if(g == NULL || g->qtVertices == 0)// se grafo nulo ou nenhum vertice alocado
    {
        printf("\n\n-> Grafo Vazio ou inesitente.\n\n");
        return;
    }
    Vizinho *atual;
    printf("\n\nAPRESENTAÇÃO DOS DADOS DO GRAFO\n");
    for(int i = 0; i < g->maxVertices; i++)
        if(g->ListaVertices[i] != NULL)// se vertice diferente de nulo
        {
            atual = g->ListaVertices[i]->comecoVizinho; //atual recebe o primeiro vizinho do vertice i
            printf("\n %d) Vertice: %d -- Seus Vizinhos: " ,i+1, g->ListaVertices[i]->dado);// printa o vertice de origem
            while (atual != NULL)
            {
                printf("-> %d distancia: %d " , atual->vizinho->dado, atual->peso);
                atual = atual->prox;
            }
        }
}

Vizinho* temVizinho(Vertice *v, Vertice *buscado){
    /*
    função verifica se existe vizinho no parametro "v" e retorn o vizinho se não returna nulo
    */
    if(v == NULL || buscado == NULL)// verica se os parametros existem
        return NULL;
    Vizinho *atual = v->comecoVizinho;
    while (atual != NULL)
    {
        if (atual->vizinho == buscado)// se atual for igual a o vertice buscado
            return atual; 
        atual = atual->prox;
    }
    return NULL;
}

int proximoVerticeIncompleto(Grafo *g , int atual){
    /*
    função se encontra o proximo vertice incompleto retorna seu indice se não retorna -1;
    */
    if(g == NULL) return -1;
    int alvo = intRand(g->qtVertices) , init = alvo;
    for (; alvo < g->qtVertices; alvo++)
        if (alvo != atual && temVizinho(g->ListaVertices[atual] , g->ListaVertices[alvo]) == NULL && g->ListaVertices[alvo]->grau < g->grauRegular)
            return alvo;
            /*
            
            1 -  A primeira condição veridica se ele não ta apontando para ele mesmo
            2 - A sungunda condição verifica se ele ja tem esse vizinho que esta sendo analizado
            3 -  A terceira condição verifica se vizinho ja atingiu o nivel necessario do grau regular 

            Se todos as condições forem concluidas significa que e o ainda tem verteces incompletos no grafo nos indices mais a frente.

            */ 
    alvo = init - 1;
    for (; alvo >= 0 ; alvo--)
        if (alvo != atual && temVizinho(g->ListaVertices[atual] , g->ListaVertices[alvo]) == NULL && g->ListaVertices[alvo]->grau < g->grauRegular)
            return alvo; 
            /*
            Mesma logica do outro so que esse ao inves de ir para +1 indece a frente ele faz o contrario e vai -1 para traz
            */
    return -1;
}
 
void preencherGrafo(Grafo *g , DadosGrafo *dg){
    /*
    Preenche o grafo com base nos dados so parametro DadosGrafo que contem tudo que e necessarios para o grafo;
    */
    if(g == NULL || dg == NULL)
    {
        if (dg != NULL) delete dg;
        return;
    }
    liberaVertices(g , g->maxVertices);

    int alvo = 0, peso;// define uma variavel alvo para ajuda a conectar os vizinhos e peso para receber o peso

    //Puxar os dados primarios que estao em dg para o grafo que vai ser preenchido
    g->direcionado = dg->direcionado;
    g->grauRegular = dg->grauRegular;

    //Enserir os vertices com base na quantidade dos vertices em dg
    for(int i = 0; i < dg->qtVertices;i++)
        inserirVertice(g, i);//Obs: como inserir ja adicionar +1 a qtVertices a cada inserção não e necessario dar g->qtVertices = dg->qtVertices

   if(g->grauRegular > -1)// se tiver valor regula > -1 ele todos os vertices teram o mesmo numero de vertices dentro do limite
   {
        for(int i = 0; i < g->qtVertices; i++)
        {
            while (g->ListaVertices[i]->grau < dg->grauRegular && (alvo = proximoVerticeIncompleto(g,i)) >= 0)
            {
                /*
                O programa vai continua se:
                1 - Se este vertice não atingiu o grau regular
                2 - Se existe alguem para o qual ele pode se conectar e alvo vai recebr o indice desse vertice
                */
                peso = intRand(500) + 1;
                conectar(g, i , alvo, peso);// Conexão estabelecida
            } 
        }
   }
   else// se não for um grau regular
   {
        /*
            FaltaNV : Recebe a quantidade de vizinhos/conexões que esse grafo vai ter atraves 
                      do calculo n(n-1) para grafos direcionados e n(n-1)/2 para grafos não
                      direcionados, porem eu modifiquei multiplicando n(n-1) ou n(n-1)/2 pela
                      fração de porcentagem preengida, p/100 aonde p e o valor inteiro da
                      porcentagem depois eu simplifiquei a função e para realizar a conta 
                      em uma linha só.
            line : Recebe de aonde vai partir essa conexão.
        */
        int FaltaNV = (dg->qtVertices*(dg->qtVertices-1) * dg->preenchimentoArestas)/(((dg->direcionado)?1:2)*100);
        int line;

        while (FaltaNV > 0)// iguanto existir vizinhos para preenhcer
        {
            //dar valores aleatorios a line e alvo
            line = intRand(g->qtVertices);
            alvo = intRand(g->qtVertices);

            /*
            O programa vai pular esta conexão se:
            1 - line tenta se conectar com sigo mesmo;
            2 - Se line ja tiver esse vizinho conectado.
            */
            if ( line == alvo || temVizinho(g->ListaVertices[line] , g->ListaVertices[alvo]))continue;
            peso = intRand(500) + 1;// peso aleatorio

            conectar(g, line , alvo, peso);//conexão

            FaltaNV--;// menos um vizinhos para conectar
        }
   }
   
    delete dg;// delete dg por ele não tem mais uso visto que o grafo ja tem estas informações;
}

DadosGrafo* getDadosGrafo(){
    /*
    Coleta dados que o usuario fornece e os valida para evitar erros na hora de gerar o grafo.
    */
    DadosGrafo *dg = new DadosGrafo;// instancia dg
    char c = ' ';

    do
    {
        printf("\n-> Quantas vertices você quer no grafo(1-%d): " , TamInit);
    } while (!letInt(dg->qtVertices)|| dg->qtVertices < 1 || dg->qtVertices > TamInit);
    
    do
        {
            printf("\n-> Direcionado(S/N): ");
            scanf("%c" , &c);
            cleanBuffer();
            if(c >='a')  c = c - 32;// Em caso de letras minusculas uso a tabela ascll para tranformalo em maiusculo.

    } while(c != 'S' && c != 'N');
    if(c == 'S') dg->direcionado = true;
    else  dg->direcionado = false;

    do{
        printf("\n-> O grafo e regular(S/N): ");
        scanf("%c" , &c);
        cleanBuffer();
        if(c >='a')  c = c - 32;

    } while(c != 'S' && c != 'N');

    if (c == 'S')
    {
        do
        {
            printf("\n-> Qual o Grau regular(1-%d): " , dg->qtVertices-1);
            // O grau regular deve ser menor que o numero de vertices desconsiderando, o vertice de origem por isso o -1.
        } while (!letInt(dg->grauRegular)|| dg->grauRegular < 1 || dg->grauRegular > (dg->qtVertices - 1));
    }
    else
    {
        do
        {
            printf("\n-> Porcentagen das arestas preenchidas(1-100): ");
        } while ( !letInt(dg->preenchimentoArestas) || dg->preenchimentoArestas > 100 || dg->preenchimentoArestas < 1);
    }
    return dg;
}

void conectandoVertices(Grafo *g){
    /*
    função para receber dados do usuario e os validar
    */
    if (g == NULL || g->qtVertices == 0)
        return;
    int v1 , v2 , peso;
    printGrafo(g);
    do{
        printf("\n\n -> Digite o inde do primeiro vertice (1-%d): " , g->qtVertices);
    } while (!letInt(v1) || v1 > g->qtVertices || v1 < 1);
    do{
        printf("\n\n -> Digite o inde do segundo vertice(1-%d): " , g->qtVertices);
    } while (!letInt(v2) || v2 > g->qtVertices || v2 < 1);
    do{
        printf("\n\n -> Distancia entre eles(1-10): ");
    } while (!letInt(peso) || peso > 500 || peso < 1);
    //Descrementa para pegar a posição real do vertice.
    v1--;
    v2--;
    conectar(g, v1, v2 , peso);// conexão
}
 
bool conectarUM(Grafo *g, int v1 , int v2 , int peso){
    /*
    Conecta apernas um vizinho "v1" a "v2" e retorn se deu certo ou não.
    Obs: essa função sozinha so da conta de grafos direcionais.
    */
    if(temVizinho(g->ListaVertices[v1], g->ListaVertices[v2]) != NULL)// verifica se "v1" ja está conectado a "v2";
        return false;
    /*
    atual : Atual recebe o inicio da lista encadeada de "v1"
    novo : E instanciado com um novo vizinho
    vizinho : So existe para facilitar a escrita
    */
    Vizinho *atual = g->ListaVertices[v1]->comecoVizinho , *novo = new Vizinho;
    Vertice *vizinho = g->ListaVertices[v2];
    /*
    instanciando os valores a novo;
    */
    novo->peso = peso;
    novo->vizinho = vizinho;
    novo->pai = g->ListaVertices[v1];
    if (atual == NULL)// se não tem ninguem na lista
    {
        g->ListaVertices[v1]->comecoVizinho = novo;
        g->ListaVertices[v1]->finalVizinho= novo;
    }
    else// se tiver gente ele aloca o novo vizinho no final da lista
    {
        g->ListaVertices[v1]->finalVizinho->prox = novo;
        g->ListaVertices[v1]->finalVizinho = novo;
    }


    g->ListaVertices[v1]->grau++;// incremente o grau da origem
    g->ListaVertices[v1]->qtVizinhos++;// incremente na quantidade de vizinhos
    if (g->direcionado && temVizinho(g->ListaVertices[v2] , g->ListaVertices[v1]) == NULL)
    {
        /*
        Validando se vai ter a necesidade de incrementar o destino "v2":
        1 - Se grafo direcioando;
        2 - Se este vizinho não existe v1 em v2;
        Por que ?
        Se o grafo for direcionado vou ter a necesidade de usar o conectaUM duas vezes 
        uma vez para os dois, então eles ja vão se encremente naturalmente, a segunda 
        condição esta ligado a condição pelo o que eu entendi grau e tudo que sai e 
        entra no vertice, por isso  se v1 não existe em v2 logo o grau de v2 não 
        foi atualizado se existe segnifica que alguem ja se conecto nele e atualizo
        o grau dele por ele.
        */
        g->ListaVertices[v2]->grau++;
        g->ListaVertices[v2]->qtVizinhos++;
    }
    return true;
}

void conectar(Grafo *g, int v1 , int v2 , int peso){
    /*
    Conecta e faz a administração de conectaUM para grafos direcionados e não direcionados.
    */
    conectarUM(g, v1, v2, peso);
    if(!g->direcionado)// se não direcionado ele conecta o v2 a v1;
        conectarUM(g, v2, v1, peso );
}

bool temVertice(Grafo *g, int dado) {
    /*
    Verifica se esse vertice existe com base no dado que e passado.
    */
    if (g == NULL || g->qtVertices == 0 || dado >= g->maxVertices) return false;
    return (g->ListaVertices[dado] != NULL)?true:false;// Acessa diretamente o indice
}

bool inserirVertice(Grafo *g , int i){
    /*
    Insere no grafo g e vai na lista de vertices e enserir no indice "i" um novo vertice
    */
    if (g == NULL || i >= g->maxVertices || g->qtVertices >= g->maxVertices || temVertice(g, i))
        return false;
    g->ListaVertices[i] =  new Vertice;
    g->ListaVertices[i]->dado = i;
    g->qtVertices++;
    return true;
}

void inserirConectar(Grafo *g , int v1 , int v2 , int peso){
    /*
    Verifica se os parametros "v1" e "v2" existes se eles não existem eles os enserir
    se ocorrer qualquer problema nesse processo ele retorna. Depois ele conectar os 
    indices v1 e v2.
    */
    if(!temVertice(g , v1) && !inserirVertice(g, v1)) return;
    if(!temVertice(g , v2) && !inserirVertice(g, v2)) return;
    conectar(g, v1, v2, peso);
}

void geraArquivoDOT(Grafo *g){
    if(g == NULL)
    {
        printf("\n\n [ERRO] -  Grafo não incializado");
        return;
    }
    FILE *arq = fopen("Meugrafo.dot" , "w");// Abrir arquivo em modo de escrita
    if (arq == NULL)return;
    
    Vizinho *atual;
    char pintar[50];// Strings para pintar os caminhos
    strcpy(pintar, "color=\"#FF0000\"");// Primeiro modo e para apenas pintas os vertices que fazem parte do caminho

    if(g->direcionado) fprintf( arq,"digraph MeuGrafo {\n");
    else fprintf( arq,"graph MeuGrafo {\n");


    for(int i = 0; i < g->maxVertices; i++)// pinta os vertices que fazem parte do caminho
        if (g->ListaVertices[i] != NULL && g->ListaVertices[i]->pintado)
            fprintf( arq, "  %d [%s];\n" , g->ListaVertices[i]->dado, pintar);

    strcpy(pintar , ", color=\"#FF0000\"");// Primeiro modo e para apenas pintas os conexões que fazem parte do caminho.
    for(int i = 0; i < g->maxVertices; i++)
    {
        if (g->ListaVertices[i] != NULL)
        {
            atual = g->ListaVertices[i]->comecoVizinho;
            while (atual != NULL)
            {
                if(g->direcionado)
                {
                    fprintf(arq, "  %d -> %d [weight=%d, label =\"%d\"%s];\n", g->ListaVertices[i]->dado, atual->vizinho->dado, atual->peso, atual->peso , (atual->pintado)?pintar:""); 
                }
                else 
                {
                    if(atual->vizinho->dado > i)
                        fprintf(arq, "  %d -- %d [weight=%d, label =\"%d\"%s];\n", g->ListaVertices[i]->dado, atual->vizinho->dado, atual->peso, atual->peso , (atual->pintado)?pintar:""); 
                }
                atual = atual->prox;
            }      
        }
    }
                
    fprintf(arq , "\n}");
    fclose(arq);
}

void lerArquivoDOT(Grafo **g){
    if(*g == NULL) {
        printf("\n\n [ERRO] - Erro ao ler o arquivo");
        return;
    }

    /*
    Esta parte dd função e apenas para ler a entrada do usuario, qual arquivo ele quer ler.
    */
    char arquivo[200];
    printf("\n\n Qual arquivo e para ler: ");
    fgets(arquivo, TamStr, stdin);
    cleanBuffer(arquivo, TamStr);

    FILE *arq = fopen(arquivo, "r");// Abrir arquivo em modo de leitura
    if (arq ==  NULL)
    {
        printf("\n\n\n ERRO AO ABRIR O ARQUIVO !!!");
        return;
    }

    inicializaGrafo(g , (*g)->maxVertices);
    
    char line[400];// esta string e para ler a linha e dela extrair seus dados.
    char primeiraLinha[200];//apenas para ler o nome do grafo que pode ser iregular.
    /*
    peso : E o peso do caminho;
    num: Apenas para guarda um valor;
    v1 : A ponta da esquerda da conexão;
    v2 : A ponta da direita da conexão.
    */
    int peso , num , v1 , v2;
    while(fgets(line , 400 , arq) != NULL && strcmp(line, "}\n") != 0)// enquanto tiver proxima linha ou line for igual a }
    {
        /*
        Os primeiro dois if são apenas para verificar se o grafo e direcionado ou não.
        */
        if(sscanf(line , "graph %[^ ] {" , primeiraLinha ) == 1)
        {
            (*g)->direcionado = false;
        }
        else if (sscanf(line , "digraph %[^ ] {" , primeiraLinha ) == 1)
        {
            (*g)->direcionado = true;
        }
        else if(sscanf(line , "  %d -> %d [weight=%d, label =\"%d\"];" , &v1 , &v2, &peso, &num) == 4)
        {
            inserirConectar(*g, v1, v2, peso);
        }
        else if(sscanf(line , "  %d -- %d [weight=%d, label =\"%d\"];" , &v1 , &v2, &peso, &num) == 4)
        {
            inserirConectar(*g , v1 , v2 , peso);
        }
    }
    printf("\n\n !!! Aquivo Lido com sucesso\n\n");
    fclose(arq);
}

void algoritmoPrim(Grafo **gr , int ind){
    /*
    O algoritmo de Prim gera uma árvore geradora mínima a partir de um vértice inicial.
    A cada passo, ele olha os vizinhos dos vértices que já estão na árvore e busca a aresta 
    de menor peso que leve a um vértice ainda não visitado. Em seguida, adiciona esse novo 
    vértice e a aresta escolhida à árvore. O processo se repete até que todos os vértices 
    do grafo original estejam conectados.
    */
    if(*gr == NULL || (*gr)->direcionado || (*gr)->qtVertices == 0 || ind >= (*gr)->maxVertices || (*gr)->ListaVertices[ind] == NULL) return; 
    
    /*
    *g : apenas para simplficar o codigo.
    *novoGrafo : vai receber a arvore minima
    */

    Grafo *g = *gr, *novoGrafo = NULL;
    inicializaGrafo(&novoGrafo, g->maxVertices);

    /*
    atual : vizinhos que o codigo esta atualmente

    min : o menor vizinho até aonde atual verifico.
    
    concluido : Quantidade de vertices concluidos, ele assumi 1 por que a origem ja e computada na conta.

    *listaConcluido : vai guardar todos os que foram adiconados no novo grafo, mas sua função 
    principal e poder checar os vizinhso de todos que ja estão no grafo para checara o menor 
    vizinho que esta conectado a um vertice que não esta no novo grafo.
    
    *listaAdicionados : Tem uma função mais simples de conferencia, campo em especifico tiver marcado
    como 'false' que dizer que o vertice em questão não foi adicionado ao novo grafo ainda.
    */
    Vizinho *min , *atual;
    int concluido = 1;
    int *listaConcluidos = new int[g->maxVertices];
    bool *listaAdicionados = new bool[g->maxVertices];

    // inicializar todos os campos como se não tivesem entrado no grafo ainda.
    for (int i = 0; i < g->maxVertices; i++) listaAdicionados[i] = false;

    listaConcluidos[0] = ind;
    listaAdicionados[ind] = true;

    // ENQUANTO TODOS OS VERTICES DO GRAFO ANTIGO FOREM MENOR QUE OS VERTICES CONCLUIDOS NO GRAFO NOVO
    while (concluido < g->qtVertices)
    {
        min = NULL;// a cada ciclo min e NULL
        /*
        FOR : O for vai percorrer todos os vizinhos dos vertices adicionados, verifica e selecionar quem e o vizinho 
        com o menor peso conectado a um vertice que não esteja no novo grafo.  
        */
        for (int i = 0; i < concluido; i++)
        {  
            /*
            Passa por todos os indices que ja estão dentro do novo grafo, verifica esse mesmo 
            indice no grafo velho e pegas os vizinho deste indice.
            */
            atual = g->ListaVertices[listaConcluidos[i]]->comecoVizinho;
            while (atual != NULL)
            {
                /*
                Verifica se o Vertice do vizinho ja esta dentro do novo grafo depois verifica se min tem algum valor, 
                se tiver valor, verifica se o peso do vizinho atual e menor que o peso do min. Se todas as condições forem
                min recebe o vizinho.
                */
                if (listaAdicionados[atual->vizinho->dado] == false && (min == NULL || min->peso > atual->peso ))
                    min = atual;
                atual = atual->prox;
            }
        }

        if (min != NULL)
        {
            /*
            Marca o novo vertice na lista de Adionados, depois adiciona ele na lista de concluidos,
            incrementando "concluidos" para o proximo vertice, logos depois conecta a Origem do "min"
            ao Vertice que pertece a o min.
            */
            listaAdicionados[min->vizinho->dado] = true;
            listaConcluidos[concluido] = min->vizinho->dado;
            concluido++;
            inserirConectar(novoGrafo, min->pai->dado, min->vizinho->dado, min->peso);
        }
    }

    // LIBERA ARRAYS ULTILIZADOS E O GRAFO ANTIGO
    delete []listaAdicionados;
    delete []listaConcluidos;
    LiberaGrafo(&g);
    *gr = novoGrafo;// APONTA O GRAFO PRINCIPAL PARA O NOVO GRAFO
}

bool menosPesado(Vizinho *a , Vizinho *b){
    //Se "a" e mais leve que "b".
    return a->peso < b->peso;
}

void algoritmoKruskal(Grafo **gr){
    if(*gr == NULL || (*gr)->direcionado || (*gr)->qtVertices == 0) return; 

    // g: grafo original de entrada
    // novoGrafo: armazena a árvore geradora mínima final
    Grafo *g = *gr, *novoGrafo = NULL;
    // vizinho: lista de arestas ou conexões do grafo original
    Vizinho **vizinhos , *atual;
    // vertices: vetor que indica a qual subgrafo cada vértice pertence
    int *vertices = new int[g->maxVertices];
    // ind: avança pelo vetor de arestas/vizinhos.
    // proxSubGrafo: identificador do próximo subgrafo a ser criado.
    // qtSubgrafo: quantidade atual de subgrafos no vetor de 'vértices'.
    // v1 e v2: índices dos dois vértices ligados pela aresta.
    int ind = 0, proxSubGrafo = 0 , qtSubGrafo = 0 , v1 , v2;
    // maxArestas: total de arestas do grafo original
    unsigned int maxArestas = 0;
    inicializaGrafo(&novoGrafo, g->maxVertices);
    for (int i = 0; i < g->maxVertices; i++)
        if (g->ListaVertices[i] != NULL)
            maxArestas += g->ListaVertices[i]->qtVizinhos;// Conta Quantas arestas tem no grafo antigo
    
    vizinhos = new Vizinho*[maxArestas];// Aloxa a exata quantidade de aresta que tem no vizinhos.

    for (int i = 0; i < g->maxVertices; i++)
    { 
        /*
        Este 'for' vai por dentro da lista 'vizinhos' todas as arestas que tem dentro do grafo antigo.
        */
        if (g->ListaVertices[i] != NULL)
        {
            atual = g->ListaVertices[i]->comecoVizinho;
            while (atual != NULL)
            {
                vizinhos[ind] = atual;
                ind++;
                atual = atual->prox;
            }
        }
        vertices[i] = -1; // inicializa todos os campos dos vertices como -1;
    }
    ind = 0;
    std:: sort(vizinhos , vizinhos + maxArestas, menosPesado);// Ordena os vizinhos da lista de "vizinhos" do menor para o maior 

    /* Continua enquanto houver arestas disponíveis (ind < maxArestas)
    e o novo grafo ainda não tiver todos os vértices ou ainda formar mais de um subgrafo */
    while (ind < maxArestas && (novoGrafo->qtVertices < g->qtVertices || qtSubGrafo > 1))
    {
        v1 = vizinhos[ind]->pai->dado;
        v2 = vizinhos[ind]->vizinho->dado;

        // Se um dos dois não foram alocados ainda
        if (vertices[v1] == -1 || vertices[v2] == -1)
        {

            if (vertices[v1] == -1 && vertices[v2] == -1)
            {
                // Se nem um dos dois foram alocados em um subGrafo exitente
                // Os dois vão ser atrelados ao mesmo subGrafo
                vertices[v1] = proxSubGrafo;
                vertices[v2] = proxSubGrafo;
                //Proximo subgrafo vai para o pro
                proxSubGrafo++;
                qtSubGrafo++;
            }
            /*
            Em caso de um dos dois não tiverem alocados em um subgrafo, o que não esta alocado
            fara parte do que esta alocado.
            */
            else if (vertices[v1] == -1)
            {
                vertices[v1] = vertices[v2];
            }
            else
            {
                vertices[v2] = vertices[v1];
            }
            //Inserir v1 ou v2 se necessario, conecta os dois.
            inserirConectar(novoGrafo , v1 , v2 , vizinhos[ind]->peso);
        }
         // Se os dois ja estiverem em um subgrafo e v1 e v2 forem de subgrados diferentes
        else if (vertices[v1] != vertices[v2])
        {
            // ref: valor ou subgrafo na lista de vértices que será substituído
            // transform: novo valor ou subgrafo que substitui onde encontrar "ref"
            int ref , tranform;
            /*
            Este 'else if' vai ver quem e subgrafo de menor categoria se e v1 ou v2, dentro da lista de vertices,
            entra no for para o mudar a catergoria do para o de categoria menor. Ex.: {0, 1, -1, 1, 0} ->
            {0, 0, -1, 0, 0}.
            */
            if (vertices[v1] < vertices[v2])
            {
                ref = vertices[v2];
                tranform = vertices[v1];
            }
            else if(vertices[v1] > vertices[v2])
            {
                ref = vertices[v1];
                tranform = vertices[v2];
            }
            for (int i = 0; i < novoGrafo->maxVertices; i++)
                    if(vertices[i] == ref) vertices[i] = tranform;

            /*
            Faz a conexão simples entre os dois sem inserir por que os dois ja existem, depois decrementa a
            quantidade de subgrafos pois um subgrafor da lista agora foi extendido a outro e não existe mais.
            */

            conectar(novoGrafo , v1 , v2 , vizinhos[ind]->peso);
            qtSubGrafo--;
        }
        ind ++;
    }

    // LIBERA ARRAYS ULTILIZADOS E O GRAFO ANTIGO
    delete []vertices;
    delete []vizinhos;
    LiberaGrafo(&g);
    *gr = novoGrafo;// APONTA O GRAFO PRINCIPAL PARA O NOVO GRAFO
}

int algoritoDijkstra( Grafo *g, int **disntanciaMinima){
    if (g == NULL || g->qtVertices < 2 || g->direcionado) return 0;
    
    int a , b; 
    // RECEBENDO ENTRADAS DO USUARIO
    do
    {
        printf("\n-> Digite indice de origem: ");
    } while ( !letInt(a) || a >= g->maxVertices || a < 0 || g->ListaVertices[a] == NULL);

    do
    {
        printf("\n-> Digite indice de destino: ");
    } while ( !letInt(b) || a >= g->maxVertices || b < 0 || g->ListaVertices[b] == NULL);

    // situacao: estado de cada vértice ('a' = atual, 'v' = visitado/mapeado, 'n' = não visitado)
    char *situacao = new char[g->maxVertices];
    // distancia: menor distância acumulada até cada vértice a partir da origem
    int *distancia = new int [g->maxVertices];
    // distanciaMinimaDesc: guarda o caminho do destino até a origem na volta para inverter depois
    int *distanciaMinimaDesc = NULL;
    // origem: vetor de ponteiros que guarda o vértice anterior no menor caminho até este vértice
    Vertice **origem = new Vertice*[g->maxVertices];
    // atualVertice: vértice sendo analisado no momento
    // destinoVertice: vértice final desejado
    Vertice *atualVertice = g->ListaVertices[a] , *destinoVertice = g->ListaVertices[b];
    // atualVizinho: variável auxiliar para percorrer os vizinhos
    Vizinho *atualVizinho = NULL;

    //Inicializa as listas da tabela de dijkstra
    for (int i = 0; i < g->maxVertices; i++)
    {
        situacao[i] = 'n';
        distancia[i] = INT_MAX;
        origem[i] = NULL;
    }
    
    distancia[a] = 0;// Inicializa na distancia acumalado da origem como 0

    // ENQUANTO NÃO CHEGAR AO DESTINO
    while (atualVertice != destinoVertice)
    {
        // indVizinho: percorre os índices dos vizinhos do vértice atual ('a')
        // prox: indica se ainda há caminho a seguir e guarda o índice do próximo vértice a visitar
        // indAtual: índice do vértice atual ('a')
        // min: começa em INT_MAX para guardar o menor valor/peso encontrado entre os vizinhos
        int indVizinho , prox = -1, indAtual,  min =INT_MAX;
        indAtual = atualVertice->dado;
        situacao[indAtual] = 'a';// inicializa o vertice que estou agora como atual.
        atualVizinho = atualVertice->comecoVizinho;

        while (atualVizinho != NULL)
        {
            indVizinho = atualVizinho->vizinho->dado;
            /*
            Se o vertice do vizinho que estou vizitando tão tiver sido vizitado('n') e a distancia do atual vertice na tabela 
            mais o peso do vizinho for menor que a distancia que ja tem no possição 'indVizinhos' na tabela distancia
            ele atualiza os valores na tabela "origem" daquele vizinho e a distancia encontrada agora que e menor.
            */
            if(situacao[indVizinho] == 'n' && (distancia[indAtual] + atualVizinho->peso)  < distancia[indVizinho])
            {
                origem[indVizinho] = atualVertice;
                distancia[indVizinho] = distancia[indAtual] + atualVizinho->peso;
            }
            atualVizinho = atualVizinho->prox;
        }
    
        /*
        Tenta encontra um vertice com distancia menor que "min" que não tenha sido 
        verificado ainda, quando encontra ele atualiza o min e prox para esse proximo caminho 
        a seguir, caso ele passa por todos e todos os caminhos estejam iguais a min conforme foram
        inicializados "prox" permanecesa como '-1' e isso sinaliza ao programa que não tem caminho
        possivel até o destino.
        */
        for (int i = 0; i < g->maxVertices; i++)
            if (situacao[i] == 'n' && distancia[i] < min)
            {
                min = distancia[i];
                prox = i;
            }
        if (prox == -1) return 0;

        situacao[indAtual] =  'v';
        atualVertice = g->ListaVertices[prox];
    }
    int i = 0 , j = 0;
    if(atualVertice == destinoVertice) 
    {
        distanciaMinimaDesc =  new int[g->qtVertices];
    
        while (origem[atualVertice->dado] != NULL){
            distanciaMinimaDesc[i] = atualVertice->dado;
            i++;
            atualVertice =  origem[atualVertice->dado];
        }
        distanciaMinimaDesc[i++] = a;
        *disntanciaMinima = new int[i];
        while (i > 0)
            (*disntanciaMinima)[j++] = distanciaMinimaDesc[--i];
    }
    
    if(distanciaMinimaDesc != NULL) delete []distanciaMinimaDesc;
    delete []origem;
    delete []distancia;
    delete [] situacao;

    return j;
}

bool pintarCaminho(Grafo*g, int *caminho , int qtCaminhos){
    if (g == NULL || g->qtVertices < 1 || caminho == NULL || qtCaminhos == 0) return false;

    Vizinho *atual;
    for (size_t i = 0; i < (qtCaminhos-1); i++)
    {
        atual = g->ListaVertices[caminho[i]]->comecoVizinho;
        g->ListaVertices[caminho[i]]->pintado = true;
        while (atual != NULL)
        {
            if (atual->vizinho->dado == caminho[i+1])
            {
                atual->pintado = true;
                if (!g->direcionado)
                    temVizinho(atual->vizinho, g->ListaVertices[caminho[i]])->pintado = true;
                break;
            }
            atual = atual->prox;
        }
        if (atual == NULL) return false;
    }
    g->ListaVertices[caminho[qtCaminhos-1]]->pintado = true;
    return true;
}