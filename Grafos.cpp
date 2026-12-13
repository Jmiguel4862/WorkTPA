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
    int cor;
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
void backtracking(Grafo *g,int *cores, int *minColor,int k = 0, int mColor = 0);
int dsatur(Grafo *g);

//FUNÇÕES AUXILIARES
void cleanBuffer(){
    //Verifica se tem alguam coisa no baffer se não tiver o usuario e obrigado a aperta enter para sair do clean buffer, validos para quando o programador usa o scanf
    char c;
    while ((c = getchar()) != '\n' && c !=  EOF);
}
void cleanBuffer(char *s , int max){
    //CleanBuffer modificado com a sobrecarga para especificamente strings, se string esta no seu tamanho maximo ele verifica o buffer e limpa mais se ela tiver no limite o usario teria que aperta enter para sair
    int tam =strlen(s) - 1;// ultimo indice
    if (s[tam] == '\n') s[tam] = '\0';// se ela tiver não tiver cheia e tiver um '\n' no meio da string ele substitui pelo '\0
    else if (tam == max) cleanBuffer();// se passo ou esta no maximo ela limpa o buffer
}
bool letInt(int &n){
    // Verifica se o int e valida ou não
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
        printf("\n10-> Colorir grafo (Backtracking)");
        printf("\n11-> Colorir grafo (Dsatur)");
        printf("\n0-> sair");
        printf("\nEscolhe: ");
        if (!letInt(op)) op = -1;
        switch (op)
        {
        case 1:
            inicializaGrafo(&grafo, TamInit);
            printf("\n\n REINICALIZADO/INICIALIZADO COM SUCESSO !!");
            break;
        case 2:
            preencherGrafo(grafo , getDadosGrafo());
            printf("\n\n PREENCHIDO COM SUCESSO !!");
            break;
        case 3:
            conectandoVertices(grafo);
            printf("\n\n CONECTADO COM SUCESSO !!");
            break;
        case 4:
            geraArquivoDOT(grafo);
            printf("\n\n GERAÇÃO CONCLUIDA COM SUCESSO !!");
            break;
        case 5:
            lerArquivoDOT(&grafo);
            printf("\n\n LEITURA CONCLUIDA COM SUCESSO !!");
            break;
        case 6:
            printGrafo(grafo);
            break;
        case 7:
            algoritmoPrim(&grafo, intRand(grafo->qtVertices-1));
            printf("\n\n CONCLUIDO COM SUCESSO !!");
            break;
        case 8:
            algoritmoKruskal(&grafo);
            printf("\n\n CONCLUIDO COM SUCESSO !!");
            break;
        case 9:
            if(caminhoInds != NULL) delete []caminhoInds;
            qtIndsCaminhos = algoritoDijkstra(grafo, &caminhoInds);
            pintarCaminho(grafo, caminhoInds,qtIndsCaminhos);
            printf("\n\n CONCLUIDO COM SUCESSO !!");
            break;
        case 10:
            if (grafo->qtVertices < 100 && grafo != NULL && grafo->qtVertices > 0)
            {
                caminhoInds = new int[grafo->qtVertices];
                qtIndsCaminhos = INT_MAX;
                for(int i = 0; i < grafo->qtVertices;i++) caminhoInds[i] = -1;
                backtracking(grafo, caminhoInds, &qtIndsCaminhos);
                printf("\n\n CONCLUIDO COM SUCESSO !!");
                delete []caminhoInds;
            }
            else
            {
                printf("\n\n [ERRO] - ERRO AO GERA COLORAÇÃO EXATA");
            }
            break;
        case 11:
            if (grafo != NULL || grafo->qtVertices < 1)
            {
                dsatur(grafo);
                printf("\n\n CONCLUIDO COM SUCESSO !!");
            }
            else
            {
                printf("\n\n [ERRO] - ERRO AO GERA COLORAÇÃO HEURIDICA");
            }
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

void liberaVertices(Grafo *g , int tamanho){
    //Libera os vizinhos e os vertices da lista encadeada de vertices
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
    // Reinializa o grafo caso 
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
    //Libera o grafo todo
    if(*g ==  NULL) return; 
    liberaVertices(*g , (*g)->maxVertices);
    delete [](*g)->ListaVertices;// libera a lista de vestices
    delete *g; // delete o grafo
    *g =  NULL; 
}
 
int intRand(int num){
    //Returna um aleatoria entre 0 e num(desconsiderando num)
    return (rand() % num);
}

void printGrafo(Grafo *g){
    //Printa o granfo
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
    //função verifica se existe vizinho no parametro "v" e retorn o vizinho se não returna nulo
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
    //função se encontra o proximo vertice incompleto retorna seu indice se não retorna -1;
    if(g == NULL) return -1;
    int alvo = intRand(g->qtVertices) , init = alvo;
    for (; alvo < g->qtVertices; alvo++)
        if (alvo != atual && temVizinho(g->ListaVertices[atual] , g->ListaVertices[alvo]) == NULL && g->ListaVertices[alvo]->grau < g->grauRegular)
            return alvo;
            /*
            
            1 -  A primeira condição verifica se ele não ta apontando para ele mesmo
            2 - A sungunda condição verifica se ele ja tem esse vizinho que esta sendo analizado
            3 -  A terceira condição verifica se vizinho ja atingiu o nivel necessario do grau regular 

            Se todos as condições forem concluidas significa que e o ainda tem vertices incompletos no grafo nos indices mais a frente.

            */ 
    
    // Volta ao ponto de partida antes do ultimo for e pula o que ja foi vizitado.
    alvo = init - 1;
    
    //Mesma logica do outro so que esse ao inves de ir para +1 ele faz o contrario e vai -1 para traz
    for (; alvo >= 0 ; alvo--)
        if (temVizinho(g->ListaVertices[atual] , g->ListaVertices[alvo]) == NULL && g->ListaVertices[alvo]->grau < g->grauRegular)
            return alvo; 
            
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

    //Inserir os vertices com base na quantidade dos vertices em dg
    for(int i = 0; i < dg->qtVertices;i++)
        inserirVertice(g, i);//Obs: como inserir ja adicionar +1 a qtVertices a cada inserção, não e necessario dar g->qtVertices = dg->qtVertices

   if(g->grauRegular > -1)// se tiver valor regula > -1 ele todos os vertices teram o mesmo numero de vertices dentro do limite
   {
        for(int i = 0; i < g->qtVertices; i++)
        {
            while (g->ListaVertices[i]->grau < dg->grauRegular && (alvo = proximoVerticeIncompleto(g,i)) >= 0)
            {
                /*
                O programa vai continua se:
                1 - Se este vertice não atingiu o grau regular
                2 - Se existe alguem para o qual ele pode se conectar e alvo vai receber o indice desse vertice
                */
                peso = intRand(500) + 1;
                conectar(g, i , alvo, peso);// Conexão estabelecida
            } 
        }
   }
   else// se não for um grau regular
   {
        /* 
        FaltaNV: total de conexões/vizinhos a gerar (n*(n-1) direcionado ou n*(n-1)/2 não direcionado),
        ajustado pela fração de preenchimento p/100 (p = porcentagem inteira) em expressão única.
        
        line: vértice de origem de onde partirá a conexão 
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
    //função para receber dados do usuario e os validar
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
    Conecta "v1" a "v2" (apenas um sentido) e retorna se teve sucesso;
    sozinha cobre apenas grafos direcionados
    */
    if(temVizinho(g->ListaVertices[v1], g->ListaVertices[v2]) != NULL)// verifica se "v1" ja está conectado a "v2";
        return false;
    // atual: aponta para o início da lista encadeada de vizinhos de "v1"
    // novo: novo nó de vizinho criado/alocado
    Vizinho *atual = g->ListaVertices[v1]->comecoVizinho , *novo = new Vizinho;
    // vizinho: atalho/referência para facilitar a escrita no código
    Vertice *vizinho = g->ListaVertices[v2];

    //instanciando os valores a "novo";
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
       Incrementa o grau/contador de "v2" apenas se o grafo for direcionado ou se ainda
       não existir aresta de "v1" para "v2" (evita contar duas vezes em grafo não direcionado) 
       */
        g->ListaVertices[v2]->grau++;
        g->ListaVertices[v2]->qtVizinhos++;
    }
    return true;
}

void conectar(Grafo *g, int v1 , int v2 , int peso){
    //Conecta e faz a administração de conectaUM para grafos direcionados e não direcionados.
    conectarUM(g, v1, v2, peso);
    if(!g->direcionado)// se não direcionado ele conecta o v2 a v1;
        conectarUM(g, v2, v1, peso );
}

bool temVertice(Grafo *g, int dado) {
    //Verifica se esse vertice existe com base no dado que e passado.
    if (g == NULL || g->qtVertices == 0 || dado >= g->maxVertices) return false;
    return (g->ListaVertices[dado] != NULL)?true:false;// Acessa diretamente o indice
}

bool inserirVertice(Grafo *g , int i){
    //Insere no grafo g e vai na lista de vertices e enserir no indice "i" um novo vertice
    if (g == NULL || i >= g->maxVertices || g->qtVertices >= g->maxVertices || temVertice(g, i))
        return false;
    g->ListaVertices[i] =  new Vertice;
    g->ListaVertices[i]->dado = i;
    g->qtVertices++;
    return true;
}

void inserirConectar(Grafo *g , int v1 , int v2 , int peso){
   /*
   Garante que v1 e v2 existam no grafo (inserindo se faltar; encerra se falhar)
   e então cria a conexão entre eles com o peso informado.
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
    unsigned int h1, h2, h3;

    if(g->direcionado) fprintf( arq,"digraph MeuGrafo {\n");
    else fprintf( arq,"graph MeuGrafo {\n");
    fprintf( arq,"  node [style=filled];\n");

    for(int i = 0; i < g->maxVertices; i++)// pinta os vertices que fazem parte do caminho
        if (g->ListaVertices[i] != NULL)
        {
            if (g->ListaVertices[i]->cor > -1)
            {
               h1 = 353 * (g->ListaVertices[i]->cor+1) % 256;
               h2 = 457 * (g->ListaVertices[i]->cor +1) % 256;
               h3 = 191 * (g->ListaVertices[i]->cor +1) % 256;
               snprintf(pintar,50,"[fillcolor = \"#%02X%02X%02X\"]",h1, h2, h3);
            }
            else 
            {
                strcpy(pintar, "");
            }
            fprintf( arq, "  %d %s;\n" , g->ListaVertices[i]->dado, pintar);
        }    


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

    // RECEBENDO ENTRADAS DO USUARIO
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
    Gera uma árvore geradora mínima (MST) a partir de um vértice inicial: a cada passo,
    escolhe a aresta de menor peso que liga um vértice já na árvore a outro ainda não
    visitado, adicionando ambos até conectar todos os vértices do grafo. 
    */
    if(*gr == NULL || (*gr)->direcionado || (*gr)->qtVertices == 0 || ind >= (*gr)->maxVertices || (*gr)->ListaVertices[ind] == NULL) return; 
    
    //*g : apenas para simplficar o codigo.
    //*novoGrafo : vai receber a arvore minima
    Grafo *g = *gr, *novoGrafo = NULL;
    inicializaGrafo(&novoGrafo, g->maxVertices);

    // atual: vizinho/aresta analisado no momento
    // min: menor peso/vizinho encontrado até agora pelo percurso atual
    Vizinho *min , *atual;
    // concluido: quantidade de vértices já na árvore (começa em 1 contando a origem)
    int concluido = 1;
    // listaConcluido: guarda os vértices já na árvore para buscar a menor aresta para fora dela
    int *listaConcluidos = new int[g->maxVertices];
    // listaAdicionados: indica se o vértice já entrou na árvore (false = ainda não adicionado)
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
   /*
   Ordena as arestas por peso crescente e, a cada passo, adiciona a menor aresta
   que liga dois subgrafos/conjuntos diferentes sem formar ciclo, unindo-os até
   conectar todos os vértices em uma árvore geradora mínima (MST). 
   */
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
        Percorre todas as arestas/vizinhos do grafo original, adicionando as arestas dentro 
        da lista de "vizinhos".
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

    /* 
    Continua enquanto houver arestas disponíveis (ind < maxArestas)
    e o novo grafo ainda não tiver todos os vértices ou ainda formar mais de um subgrafo 
    */
    while (ind < maxArestas && (novoGrafo->qtVertices < g->qtVertices || qtSubGrafo > 1))
    {
        v1 = vizinhos[ind]->pai->dado;
        v2 = vizinhos[ind]->vizinho->dado;

        // Se um dos dois não foram alocados ainda
        if (vertices[v1] == -1 || vertices[v2] == -1)
        {

            if (vertices[v1] == -1 && vertices[v2] == -1)
            {
                // Se nenhum dos dois foram alocados em um subGrafo exitente
                // Os dois vão ser atrelados a um novo subGrafo
                vertices[v1] = proxSubGrafo;
                vertices[v2] = proxSubGrafo;
                //Proximo subgrafo vai para o proximo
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
            //Inserir v1 ou v2 se necessario e conecta os dois.
            inserirConectar(novoGrafo , v1 , v2 , vizinhos[ind]->peso);
        }
         // Se os dois ja estiverem em um subgrafo e v1 e v2 forem de subgrados diferentes
        else if (vertices[v1] != vertices[v2])
        {
            int maior , menor;
            /* 
            Define que o subgrafo menor ("maior") será substituído pelo maior ("menor"),
            ex.: {0, 1, -1, 1, 0} -> {0, 0, -1, 0, 0} ao unificar 1 em 0 
            */
            if (vertices[v1] < vertices[v2])
            {
                maior = vertices[v2];
                menor = vertices[v1];
            }
            else if(vertices[v1] > vertices[v2])
            {
                maior = vertices[v1];
                menor = vertices[v2];
            }
            for (int i = 0; i < novoGrafo->maxVertices; i++)
                    if(vertices[i] == maior) vertices[i] = menor;

            /*
            Liga dois vértices de subgrafos distintos já existentes e diminui a contagem
            de subgrafos, pois os dois conjuntos passam a formar um só 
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

int algoritoDijkstra( Grafo *g, int **distanciaMinima){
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
        Busca o próximo vértice não visitado ('n') com menor distância acumulada;
        se não achar nenhum alcançável (prox continua -1), encerra sem caminho
        ja que todos os 'ints' da tabela "distancia" = "min". 
        */
        for (int i = 0; i < g->maxVertices; i++)
            if (situacao[i] == 'n' && distancia[i] < min)
            {
                min = distancia[i];
                prox = i;
            }
        if (prox == -1) return 0;
        // Assume o vertice atual como verificado 'v' na tabela de "situação"
        situacao[indAtual] =  'v';
        // Vai para o proximo("prox") vertice para verfica seus possiveis caminhos.
        atualVertice = g->ListaVertices[prox];
    }
    /*
    Após calcular as distâncias e o caminho anterior de cada vértice,
    reconstrói o caminho do destino até a origem em "distanciaMinimaDesc"
    e depois inverte para salvar na ordem certa em "distanciaMinima".
    */
    int i = 0 , j = 0;
    distanciaMinimaDesc =  new int[g->qtVertices];// aloca memoria mais que necessaria em distanciaMinimaDesc

    //Começa no destino, salva o vértice no vetor e volta pelo anterior ("origem") até a origem(com origem 'NULL').
    while (origem[atualVertice->dado] != NULL){
        distanciaMinimaDesc[i] = atualVertice->dado;
        i++;// encremeta i para saber exatamente quantos vertices tem no caminho.
        atualVertice =  origem[atualVertice->dado];
    }
    //Adiciona a origem a lista tambem e depois incrementa a quantidade de vertices na lista.
    distanciaMinimaDesc[i++] = a;
    *distanciaMinima = new int[i];// Aloca exatamente a quantidade necessaria.

    //Inverte a lista para jogas todos que estão em "distanciaMinimaDesc" na outra lista na ordem correta.
    while (i > 0)
        (*distanciaMinima)[j++] = distanciaMinimaDesc[--i];
    
    // LIBERANDO VETORES QUE FORAM ULTILADOS
    delete []distanciaMinimaDesc;
    delete []origem;
    delete []distancia;
    delete [] situacao;

    return j;// Retorna a quantidade de vertices que foram percorridos até chegar no caminhos.
}

bool pintarCaminho(Grafo *g, int *caminho, int qtCaminhos){
    /* 
    Marca os vértices e arestas do "caminho" como pintados no grafo;
    retorna false se a entrada for inválida ou se algum passo do caminho não existir 
    */

    // Valida ponteiros, grafo não vazio e caminho com pelo menos 1 vértice 
    if (g == NULL || g->qtVertices < 1 || caminho == NULL || qtCaminhos == 0) return false;

    Vizinho *atual;
  
    
    //Percorre cada par consecutivo (caminho[i] -> caminho[i+1]) do caminho
    for (size_t i = 0; i < (qtCaminhos - 1); i++)
    {
        atual = g->ListaVertices[caminho[i]]->comecoVizinho; //Início da lista de vizinhos de caminho[i]
        g->ListaVertices[caminho[i]]->pintado = true;        //Marca o vértice atual como pintado

        //Procura a aresta que liga caminho[i] a caminho[i+1]
        while (atual != NULL)
        {
            if (atual->vizinho->dado == caminho[i + 1])
            {
                atual->pintado = true; // Pinta a aresta de ida

                //Em grafo não direcionado, também pinta a aresta de volta
                if (!g->direcionado)
                    temVizinho(atual->vizinho, g->ListaVertices[caminho[i]])->pintado = true;
                break;
            }
            atual = atual->prox;
        }

        //Se não encontrou a conexão para o próximo vértice, o caminho é inválido
        if (atual == NULL) return false;
    }
    //Marca o último vértice do caminho como pintado e confirma sucesso
    g->ListaVertices[caminho[qtCaminhos - 1]]->pintado = true;
    return true;
}


void backtracking(Grafo *g,int *cores, int *minColor,int k , int mColor){
    /*
    VALIDAÇÃO SE E POSSIVEL FAZER A RECURSÃO
        1 CONDIÇÃO: verifica se a coloração ja atingiu a menor numero de cores nesta recursão, se ja ele ja corta aqui 
        serve como poda para tentar deixa o codigo mais rapido

        2, 3, 4 CONDIÇÃO: Servem para verifica se o as condições são validas
    */
    if ( mColor >= *minColor || g == NULL || cores == NULL || g->qtVertices == 0 )
        return;
    //CODIÇÃO DE PARADA - verifica se  k (vetetices colorido) e igual qtVertices
    else if (k == g->qtVertices)
    {
        // Atribui a nomero de colores usado nessa coloração"*int" para colorir os vertices
        *minColor = mColor;
        // Colori o grafo com as devidas cores encontradas
        for (int i = 0; i < g->qtVertices; i++)
            g->ListaVertices[i]->cor = cores[i];
        return;
    }
    //v = Primeiro vertice não colorido encontrado na lista de cores
    int v = -1;
    Vizinho *atual;
    //disponivel = Marcas quantas cores temos disponiveis, +1 caso seja necessario escolher uma nova cor.
    bool disponivel[mColor+1];
    for (int i = 0; i < (mColor+1); i++)disponivel[i] = true;// inicializa todos como true

    // Encontra o primeiro vertice sem cor na lista
    for(int i = 0; i < g->qtVertices;i++) 
        if (cores[i] == -1)
        {
            v = i;
            break;
        }
    
    atual = g->ListaVertices[v]->comecoVizinho;

    //Busca na vizinhança do vertices verifica se seus vizinhos tem quer se tiver aloca no array de cores que esta cor esta indisponivel 'false'
    while (atual != NULL)
    {
        if(cores[atual->vizinho->dado] != -1) 
            disponivel[cores[atual->vizinho->dado]] = false;
        atual = atual->prox;
    }

    // Busca a primeira cor disponivel no array
    for(int i = 0; i < (mColor + 1);  i++)
        if (disponivel[i] == true)
        {
            cores[v] = i;// marca a cor disponivel
            //chama recursivamente, verificando se a cor do vestice e um cor que ainda não foi usada ou se foi uma cor ja existente 
            backtracking(g, cores , minColor, k+1 ,(i == mColor)? (i+1):mColor);
            cores[v] = -1;//volta a -1
            // testa todas as cores disponiveis para o vestice atual.
        }
}

int dsatur(Grafo *g){
    int coresCompletas = 0, cores = 0 , maiorGrau;
    int  verticeColorido[g->qtVertices];
    bool Disponiveis[g->qtVertices];
    for (int i = 0; i < g->qtVertices; i++) verticeColorido[i] = -1;

    while (coresCompletas < g->qtVertices)
    {
        maiorGrau = 0;
        for(int i = 0; i < g->qtVertices;i++)
        {
            if (verticeColorido[i] == -1 && g->ListaVertices[i]->grau > maiorGrau)
                maiorGrau = g->ListaVertices[i]->dado;
            Disponiveis[i] = true;
        }
        Vizinho *atual = g->ListaVertices[maiorGrau]->comecoVizinho;
        while (atual != NULL)
        {
            if (verticeColorido[atual->vizinho->dado] != -1)
                Disponiveis[verticeColorido[atual->vizinho->dado]] = false;
            atual = atual->prox;
        }
        for (int i = 0; i < (cores+1); i++)
            if (Disponiveis[i] == true)
            {
                g->ListaVertices[maiorGrau]->cor =  i;
                verticeColorido[maiorGrau] = i;
                if(i == cores) cores++;
                coresCompletas++;
                break;
            }
    }
    return cores;
}  